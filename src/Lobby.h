#pragma once

#include "SaveIndex.h"
#include "Sidecar.h"
#include "core/LobbyRules.h"

// Lobby flow:
//   Main menu (auto, or the hotkey)
//     -> "coc <lobby cell>" starts a throwaway game; saving is blocked in it
//     -> once the player has settled in the cell: hide other NPCs and the HUD,
//        park the player as a fixed camera, and spawn one actor per character
//        at the cell's layout spots (CharSelectLayouts.ini) with their
//        RaceMenu preset and worn gear
//     -> the select menu (SelectMenu) drives Play / Load / main menu actions
//     -> PLAY clears RaceMenu's lobby presets, then calls
//        BGSSaveLoadManager::Load; saving, controls and the HUD come back when
//        the load starts (PreLoadGame)

namespace charselect::lobby
{
	// State and StateName come from core/LobbyRules.h.

	// What the menu shows for one character.
	struct SlotView
	{
		std::string            name;
		std::uint32_t          level{ 0 };
		std::string            race;
		std::string            location;
		std::string            lastPlayed;
		std::string            latestSave;  // file name with .ess, what ENTER loads
		bool                   ready{ false };
		bool                   failed{ false };  // their look couldn't be shown; still playable
		RE::ObjectRefHandle    ref;
		float                  lateral{ 0.0f };  // left (-) / right (+) of the camera, for card order
		RE::NiPoint3           pos;              // where the character stands (its spot)
		bool                   placeholder{ false };  // no captured appearance yet: a hooded stand-in, still playable
	};

	[[nodiscard]] State                 GetState();
	[[nodiscard]] std::vector<SlotView> GetSlots();
	// Cheap per-frame query for the menu.
	struct SlotStatus
	{
		bool                ready{ false };
		bool                failed{ false };
		RE::ObjectRefHandle ref;
	};
	[[nodiscard]] std::vector<SlotStatus> GetSlotStatus();

	// All of these run under GameLock (Util.h): from SKSE messages, menu
	// events or tasks.
	void RequestEnter();  // from the main menu; with no characters, the failure handler runs
	void OnLoadingMenuOpened();
	void OnLoadingMenuClosed();
	// The lobby's game is starting to run: its loading screen closed while the
	// lobby is starting. Hides the HUD and mutes its sounds at once, from that
	// menu event (the UI thread), before the game's next frame: the game
	// discovers the lobby's location in its first moments, and the HUD plays
	// the discovery music.
	void HideHudAsGameStarts();
	void OnPreLoadGame();
	// Any lobby game is over once the main menu is back (e.g. after New Game
	// or Classic Menu); forget it so saves are captured and the next lobby starts.
	void OnMainMenuOpened();
	// A load started from the lobby in the last minute hasn't succeeded: the main
	// menu showing now means the game gave up on it, so don't re-enter the lobby.
	[[nodiscard]] bool LoadFailedRecently();
	void               ClearLoadFailure();
	void OnPostLoadGame(bool a_success);
	void OnLoadListOpened();  // LOAD: the Journal opens over the lobby
	void OnJournalClosed();   // brings the select screen back after a cancelled LOAD
	void OnNewGame();        // SKSE NewGame: blocks saving in the lobby's game at once
	// An object's 3D loaded (TESObjectLoadedEvent): anyone arriving in the
	// lobby is hidden at once instead of at the next sweep.
	void OnObjectLoaded(RE::FormID a_formID);

	// Actions from the select menu.
	void Play(std::size_t a_slot);  // latest save
	void Summon();                                           // re-run the layout
	void Highlight(std::size_t a_slot);                      // move the light to this character
	[[nodiscard]] std::size_t HighlightedSlot();             // the character the light is on

	// Layout editor panel (F8): pick the camera or a character and move it
	// with on-screen arrows; only what was changed is saved to Layout.ini.
	// Target 0 is the camera, target i+1 is slot i.
	struct EditTarget
	{
		std::string label;   // "Camera", "3  Ingrid"
		std::string kind;    // "view", "standing", "seated", ...
		std::string detail;  // position and heading
		std::string note;    // why it can't be moved, if it can't
		bool        movable{ true };
		bool        camera{ false };
		// Characters only: what the pose pickers show.
		std::string rest;      // "warm hands"
		std::string select;    // "draw weapon", "same as at rest"
		std::string seat;      // "Bench", "none", ...
		std::string poseNote;  // e.g. a seated pose with no seat
		// What they wear; not for a placeholder, which has no outfit.
		bool        dressable{ false };
		std::string headwear;  // "shown" or "hidden"

		bool operator==(const EditTarget&) const = default;
	};
	enum class EditField
	{
		kRest,
		kSelect,
		kSeat,
		kHeadwear,
	};
	[[nodiscard]] bool                    IsRevealed();  // the select screen has replaced the splash
	[[nodiscard]] bool                    IsEditorOpen();
	[[nodiscard]] std::vector<EditTarget> GetEditTargets();  // any thread
	void                                  OpenEditor();
	void                                  CloseEditor(bool a_save);  // false: revert unsaved changes
	// Moves a target relative to the camera's view: forward is away from the
	// camera, right is screen-right. Turn and tilt in radians (tilt: camera only).
	void EditNudge(std::size_t a_target, float a_forward, float a_right, float a_up, float a_turn, float a_tilt);
	void EditFocus(std::size_t a_target);  // the light follows the character being edited
	// Steps a character's rest pose, select pose or seat, or shows or hides
	// their headwear (a_dir +1/-1), applied live and saved with the rest of
	// the panel's changes (headwear to their outfit file, not the layout).
	void EditCycle(std::size_t a_target, EditField a_field, int a_dir);
	void EditResetCell();                  // back to the built-in layout for this cell

	// Mods' message boxes that pop up in the lobby are removed before they
	// show (the lobby is a throwaway game); see rules::ShouldDismissMessageBoxes.
	// Call once, at DataLoaded. Outside the lobby it changes nothing.
	void InstallMessageBoxFilter();

	// The lobby's view is set on the world camera every frame while the
	// lobby is up, whatever camera state another mod switches to. Call once,
	// at DataLoaded. Outside the lobby it changes nothing.
	void InstallCameraHook();

	// The lobby's game is ending (MAIN MENU, NEW GAME, QUIT, or the Journal's
	// Quit): nothing in the lobby acts on its world any more, and the main
	// menu forgets it.
	void BeginLeaving(std::string_view a_why);

	// Gives the player back saving, controls, the HUD and the game's own
	// weather: at the main menu, as a save loads, and on quitting. Safe to
	// call more than once.
	void Teardown();

	// RaceMenu keeps the lobby faces mapped by actor base pointer and never
	// clears them on load (its Revert is empty); a recycled pointer in the next
	// game could pick one up. Clears them, then runs a_then as a task (after
	// a timeout if RaceMenu doesn't answer).
	void ClearPresets(std::function<void()> a_then = {});
	// Drops every lobby character's link to their furniture. Call before the
	// lobby's game is torn down (a load, or back to the main menu): a link
	// whose target is freed first crashes the engine.
	void UnlinkSeats();

	// Called if the lobby could not be entered, so the frontend can fall back.
	// a_nothingToShow: there are no saved characters yet (a new player), not
	// an error.
	void SetFailureHandler(std::function<void(std::string_view a_reason, bool a_nothingToShow)> a_handler);
	// Called once characters are spawned and the select menu should appear.
	void SetReadyHandler(std::function<void()> a_handler);
}
