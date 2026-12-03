#pragma once
//  The on-screen touch controls: a movement stick, an attack ring, and pinch to
//  zoom.
//
//  These live above the client rather than inside its UI system. They are input
//  transducers - their whole job is to turn a touch into something the client
//  already understands - and keeping them out of the game code means SOURCE
//  stays byte-identical to the PC build.
//
//  Touches are offered here first. A control that owns a touch claims it and the
//  client never sees it; everything else falls through unchanged, so tapping the
//  world or the game's own windows still works.

//  extern "C" on every entry point, and it is not decoration: ran_ios_main.mm
//  declares these inside an extern "C" block, so a C++-linkage definition here
//  gives the linker a mangled name to look for and an unmangled one to find.
//  That was five undefined symbols at the end of an otherwise complete iOS
//  build. Android never noticed because android_main.cpp includes this header
//  and agreed with it either way.

//  Called once the GL context exists.
extern "C" void RanTouch_Init(int surfaceWidth, int surfaceHeight);
extern "C" void RanTouch_Shutdown(void);

//  The surface changed size.
extern "C" void RanTouch_Resize(int surfaceWidth, int surfaceHeight);

//  Pointer events, in surface pixels. Return non-zero when the touch UI has
//  taken the event and the client should not see it.
//
//  `id` is the platform's pointer id, so multiple fingers stay distinct: the
//  stick and the attack ring can be held at once, which is the whole point.
extern "C" int RanTouch_PointerDown(int id, float x, float y);
extern "C" int RanTouch_PointerMove(int id, float x, float y);
extern "C" int RanTouch_PointerUp(int id, float x, float y);

//  Per-frame update; drives held buttons and re-targets the stick.
extern "C" void RanTouch_Frame(float elapsedSeconds);

//  Draws the controls. Called after the client's frame, before the swap.
extern "C" void RanTouch_Render(void);

//  What the game side reads each frame. Kept as plain C so the guarded hook in
//  the client can call them without pulling in any of this header's neighbours.
extern "C" int RanTouch_GetStick(float *outX, float *outY, float *outMag);
extern "C" int RanTouch_ConsumeButton(int *outSlot);

//  What ConsumeButton reports. Non-negative values are quick-slot indices, so
//  the special buttons take negative codes and the caller can switch on one
//  field.
#define RANTOUCH_SLOT_ATTACK      (-1)
//  The skill pages, one button each. They were two arrows that stepped a
//  counter; F1..F4 is what the tray itself listens for, so a button per page
//  says where you are as well as where you are going.
#define RANTOUCH_SLOT_F1          (-2)
#define RANTOUCH_SLOT_F2          (-3)
#define RANTOUCH_SLOT_AUTO        (-4)
#define RANTOUCH_SLOT_PK          (-5)
#define RANTOUCH_SLOT_PICKUP      (-6)
#define RANTOUCH_SLOT_CAMLOCK     (-7)
#define RANTOUCH_SLOT_VEHICLE     (-8)
#define RANTOUCH_SLOT_MENU        (-9)
#define RANTOUCH_SLOT_F3          (-10)
#define RANTOUCH_SLOT_F4          (-11)
#define RANTOUCH_SLOT_CHAT        (-12)
//  Peace / battle mode - what the X key toggles. Lit in battle mode; the client
//  sets that from the character's own state (RanTouch_SetToggle).
#define RANTOUCH_SLOT_FIST        (-13)
//  Auto-hunt (the bot). Shown only while the client says the server allows it
//  (RanTouch_SetBot); lit while hunting, with a ring of today's time left.
#define RANTOUCH_SLOT_BOT         (-14)
//  Walk (2026-11-07, the user: "add the walk btn, make sure it config the hub").
//  A walk lock: lit, the character walks however far the stick is pushed.
#define RANTOUCH_SLOT_WALK        (-15)
//  Rest screen (save battery), shown only while the bot runs (2026-11-07, the
//  user: "the btn save battery should be small btn and not middle of the
//  screen"). Was a wide button across the middle (CMobileRestPrompt).
#define RANTOUCH_SLOT_REST        (-16)
extern "C" void RanTouch_SetRestButton(int show);
extern "C" void RanTouch_SetBot(int show, float leftFrac);
//  1 once after the bot button was held for half a second (the bot settings).
//  A short press comes through RanTouch_ConsumeButton as RANTOUCH_SLOT_BOT, on release.
extern "C" int  RanTouch_ConsumeBotHold(void);
//  1 once after the PK button was held for half a second (2026-11-07): who PK
//  may target. A short press comes through RanTouch_ConsumeButton as
//  RANTOUCH_SLOT_PK, on release.
extern "C" int  RanTouch_ConsumePKHold(void);

//  Where the client put its quick-skill slots, as fractions of the surface, so
//  the overlay can draw a round rim over each one.
//
//  The slots are the client's own square controls. Their frame art is switched
//  off and this rim is drawn on top, thick enough to cover the corners of the
//  square icon underneath - which leaves a circular window onto the icon. It has
//  to be an overdraw rather than a mask because the overlay renders after the
//  client, so there is no way to put anything behind the icon.
#define RANTOUCH_MAX_SKILL_CIRCLES 10
//  filled[i] != 0 means the slot holds a skill and gets a solid face; a zero
//  draws it as glass - an outline you can still drop onto, with the game
//  showing through.
//  cool[i] is how much of the skill's delay is still to run, 0..1. It is drawn
//  as the client draws it: a dark wipe over the bottom of the button, shrinking
//  as the skill comes back.
extern "C" void RanTouch_SetSkillCircles(int count, const float *cx,
                                         const float *cy, const float *r,
                                         const int *filled, const float *cool);

//  Light a toggle button up. The overlay does not decide whether auto-target or
//  PK is on - the client owns that - so it has to be told what to draw.
extern "C" void RanTouch_SetToggle(int slot, int on);

//  Blink a yellow ring round the menu button: an event has opened, or a quest
//  step is waiting, while the menu (where those icons live) is shut.
extern "C" void RanTouch_SetMenuAlert(int on);

//  Where to put the ride button, as a fraction of the surface, and whether to
//  show it at all.
//
//  The client owns the position because the button belongs beside the chat and
//  the chat is dragged and resized; the overlay owns the size and the drawing,
//  so it comes out identical to the attack ring and the mode toggles rather
//  than merely similar to them.
extern "C" void RanTouch_SetVehicleButton(float cx, float cy, int show);
//  0: the client draws the open chat's fold plate itself (the redesigned
//  chat, in the chosen window style); the press is still taken here.
extern "C" void RanTouch_SetChatPlateArt(int on);

//  Where to put the chat button, and which one it is.
//
//  mode 0 hides it, 1 draws the collapse control that folds the chat away, and
//  2 the chat icon that brings it back. One button in two states rather than
//  two buttons, so it stays in the same place across the fold: the icon comes
//  up under the thumb that just put the chat away.
//  In mode 1 the button is a small plate on the window frame rather than a
//  round control, and this is its half-width as a multiple of the half-height
//  the client passes in `r`. Shared because the client places it by its RIGHT
//  edge - 5 units in from the chat's - and only the overlay knows how wide it
//  draws.
//  Measured off the painted plate in the sheet - it is 178 x 144 inside its
//  256 cell - so the button the finger gets is exactly the plate that is drawn.
#define RANTOUCH_CHATBAR_ASPECT 1.236f

/*  Tap feedback: a ring wherever the screen is touched. Drawn last in the
    frame (D3D shim Present); switched from Settings > Function.        */
/*  The open chat's fold plate, drawn by the interface right after the chat
    window (folded, the button is drawn in the pad pass).                  */
extern "C" void RanTouch_RenderChatOpen(void);
extern "C" void RanTouch_SetTapEffect(int on);
extern "C" void RanTouch_RenderTapFx(void);
/*  1 while the attack button is held: the client shows the attack range. */
extern "C" int  RanTouch_AttackHeld(void);
/*  The bot score's device half, taken (and cleared) once a minute: presses
    on attack and the skill circles, distinct pixels they hit, and the
    spread of the gaps between them x1000 (0 = too few to say).           */
extern "C" void RanTouch_TakeBotStats(int *taps, int *spots, int *gapCV1000);
/*  Auto-click count: a touch-down Android marked as injected by an
    accessibility service (Android 12+). iOS has no such mark: never called. */
extern "C" void RanTouch_NoteInjectedDown(void);
extern "C" int  RanTouch_TakeInjected(void);
/*  Precise auto-click figures (2026-12-03). The platform passes every touch's
    raw panel point, its own input timestamp (ns) and the injected mark BEFORE
    RanTouch_PointerDown / RanTouch_PointerUp. Only INJECTED presses on attack
    and the skill circles are measured. Taken once a minute:
      presses  injected attack/skill presses
      top      how many of them hit the single most used exact raw point
      still    how many lifted at exactly the point they went down
      dur10    spread (std dev) of their down->up times, x10 ms (0 = too few)
      gap1000  spread (CV) of the gaps between them x1000 (0 = too few)
    iOS has no injected mark: nothing is ever measured there.             */
extern "C" void RanTouch_NoteDownRaw(int id, float rawX, float rawY, long long tNs, int injected);
extern "C" void RanTouch_NoteUpRaw(int id, float rawX, float rawY, long long tNs);
extern "C" void RanTouch_TakeClickStats(int *presses, int *top, int *still, int *dur10, int *gap1000);

extern "C" void RanTouch_SetChatButton(float cx, float cy, float r, int mode);

//  Which skill page the tray is showing, 1..4, for the page readout.
extern "C" void RanTouch_SetSkillPage(int page);

//  The skill icons, drawn by the overlay so they can be cropped to their round
//  button. Positions and radii are in surface pixels; the UVs come straight
//  off the control the icon was taken from.
//  The potion tray's slots, drawn round to match the skill slots. Same shape
//  of hand-over: the client owns the slots and says where they are.
//  dim[i] is the PC's own fade: the client draws a quick slot's picture at
//  alpha 160/255 when the bag no longer holds the item it is bound to - which
//  is what the player sees the moment they pick that item up. 1.0 is full.
extern "C" void RanTouch_SetPotionIcons(int count, const unsigned *tex,
                                        const float *cx, const float *cy, const float *r,
                                        const float *u0, const float *v0,
                                        const float *u1, const float *v1,
                                        const float *dim);

//  The corner icons - quest box, small party frame - and what the editor did
//  to them. Set by the client each frame, read back by it the next.
extern "C" void RanTouch_SetCornerBox(int i, float cx, float cy, float r);
extern "C" void RanTouch_GetCornerAdjust(int i, float *dx, float *dy, float *scale);

//  The client's HUD windows (health, minimap, buffs, target, quest helper) as
//  rects, and the offset / absolute size the editor gives each.
extern "C" void RanTouch_SetWinBox(int i, float x, float y, float w, float h);
extern "C" void RanTouch_GetWinAdjust(int i, float *dx, float *dy, float *scale);
//  The kill feed's row count, 1..10, as set in the HUD editor (window slot 6).
extern "C" int  RanTouch_GetKillFeedRows(void);
//  The chat box's height against its designed 210, 0.6..1.5 (window slot 7).
extern "C" float RanTouch_GetChatHeightScale(void);

//  How big the player has asked the skill slots to be.
extern "C" float RanTouch_GetSkillScale(void);

//  Per-slot size, on top of the group's: every button sizes on its own.
extern "C" float RanTouch_GetSkillSlotScale(int i);
//  Taken off the HUD in the editor (and not while it is open): park it.
extern "C" int RanTouch_IsSkillSlotHidden(int i);
extern "C" int RanTouch_IsPotionSlotHidden(int i);
extern "C" int RanTouch_IsCornerHidden(int i);
//  The top target panel taken off in the editor (2026-11-15): do not show it.
extern "C" int RanTouch_IsTargetPanelHidden(void);
//  The HUD editor tools, for the game window that shows them (CMobileHudEditBar, 2026-11-15).
extern "C" void RanTouch_EditTool(int t, float held);
extern "C" void RanTouch_SetEditPanelRect(float x, float y, float w, float h);
extern "C" void RanTouch_SuggestEditPanel(float w, float h, float *x, float *y);
extern "C" int  RanTouch_GetEditInfo(int *grp, int *slot, int *size, int *alpha, int *flags);
extern "C" float RanTouch_GetPotionSlotScale(int i);

//  Where potion slot i has been dragged, in pixels, on top of the row.
extern "C" void RanTouch_GetPotionSlotOffset(int i, float *dx, float *dy);

//  The box the skill slots occupy, so the potion row can sit on top of them.
extern "C" int  RanTouch_GetSkillBounds(float *cx, float *top, float *width);

//  Where the player has dragged the potion row in the HUD editor.
extern "C" void RanTouch_GetPotionAdjust(float *dx, float *dy, float *scale);

//  The painted sheet the controls are drawn from: one texture, sixteen cells
//  in a 4 x 4 grid. Handed over by the client, which owns the texture. Pass 0
//  and the overlay falls back to drawing the controls as shapes.
extern "C" void RanTouch_SetHudSheet(unsigned tex, int w, int h);

extern "C" void RanTouch_SetSkillIcons(int count, const unsigned *tex,
                                       const float *cx, const float *cy, const float *r,
                                       const float *u0, const float *v0,
                                       const float *u1, const float *v1);

//  Where the attack button sits, as a fraction of the surface: cx of the width,
//  cy and r of the height. Fractions rather than pixels so the client can lay
//  its own controls out around the button in its own coordinate space without
//  either side knowing the other's resolution.
//
//  This is how the quick-skill tray finds its arc. The tray is the client's
//  own control - it draws the skill icons, the cooldowns and the keys - so the
//  overlay does not duplicate it, it just tells it where to go.
extern "C" void RanTouch_GetAttackCircle(float *cx, float *cy, float *r);

//  The stick as drawn (its base ring), the same way: cx of the width, cy and r
//  of the height. Windows that grow down the left edge stop above it.
extern "C" void RanTouch_GetStickCircle(float *cx, float *cy, float *r);

//  Is a two-finger pinch in progress?
//
//  The touch layer has to know, because a pinch is two fingers moving and the
//  drag gesture would otherwise read that movement as a camera drag - so zooming
//  rotated the view at the same time.
extern "C" int RanTouch_IsPinching(void);
//  Pinch-to-wheel while the pad is down: on for the character-create screen.
extern "C" void RanTouch_SetLobbyPinch(int on);

//  Whether the controls should be shown at all. They are hidden outside the
//  world - there is nothing to steer on the login screen, and a stick sitting
//  over the server list would only eat taps.
extern "C" void RanTouch_SetActive(int active);
//  Overlay-wide alpha multiplier, 0..1 (the chat page fades it out as it
//  slides in). At 0 nothing is drawn.
extern "C" void RanTouch_SetDim(float k);
extern "C" int  RanTouch_IsActive(void);

//  Photo mode: the client's interface is off; the pad draws only a close
//  button top right and every other touch goes to the world (camera, zoom).
//  The client sets it each frame from its own state and polls the close.
extern "C" void RanTouch_SetPhotoMode(int on);
extern "C" int  RanTouch_IsPhotoMode(void);
extern "C" int  RanTouch_ConsumePhotoExit(void);
//  Photo mode's emote button (under the X): a tap since the last call; and
//  whether the emote list is open (the button is lit).
extern "C" int  RanTouch_ConsumePhotoEmote(void);
extern "C" void RanTouch_SetPhotoEmoteOpen(int open);
//  Its names button (under the emote one): a tap since the last call; and
//  whether names are shown now (the button is lit, not struck through).
extern "C" int  RanTouch_ConsumePhotoNames(void);
extern "C" void RanTouch_SetPhotoNamesOn(int on);

//  Rest screen (SOURCE MobileRestScreen.h): every touch is eaten; the first
//  lift is a wake (ConsumeRestExit). The frame loops slow down while it is on.
extern "C" void RanTouch_SetRestMode(int on);
extern "C" int  RanTouch_IsRestMode(void);
extern "C" int  RanTouch_ConsumeRestExit(void);

//  The player's HUD arrangement: move, size and opacity per control group,
//  edited on screen. Layout is kGrpCount * 4 floats (dx, dy, size, opacity).
extern "C" void RanTouch_SetEditMode(int on);
extern "C" int  RanTouch_IsEditMode(void);
extern "C" int  RanTouch_GetHudLayout(float *out, int max);
extern "C" void RanTouch_SetHudLayout(const float *in, int n);
extern "C" int  RanTouch_HudSavedGeneration(void);
//  Per-slot nudge for the client's skill slots, as a fraction of the surface.
extern "C" void RanTouch_GetSkillSlotOffset(int slot, float *fx, float *fy);
//  The editor's layer, drawn after the client's interface so it is on top.
extern "C" void RanTouch_RenderEditTop(void);

//  The chat fold button, drawn after the interface so it is over the window it
//  belongs to. Everything else on the pad draws under the windows.
extern "C" void RanTouch_RenderChatTop(void);

//  Skill aim, RoV-style (2026-10-04). A finger on a filled skill button is the
//  overlay's: lifted inside the dead zone it is a tap, dragged it aims, lifted
//  on the cancel circle it is nothing.
//
//  While a skill is held: which slot (index into the circles the client set),
//  whether it has left the dead zone, the drag direction in screen space (unit,
//  y down), how far along the knob's travel (0..1), and whether it is over the
//  cancel circle. Returns 0 when no skill is held.
extern "C" int  RanTouch_GetSkillAim(int *slot, int *aimed, float *dx, float *dy,
                                     float *mag, int *cancel);
//  One per lift that should cast: aimed 0 is a tap, 1 an aimed release with
//  the direction and distance it was let go at. Cancelled lifts queue nothing.
extern "C" int  RanTouch_ConsumeSkill(int *slot, int *aimed, float *dx, float *dy, float *mag);
//  Settings > Function. Off: dragging does not aim, every lift is a tap.
extern "C" void RanTouch_SetSkillAim(int on);
//  Settings > Function "fixed joystick" (2026-11-13). 1: the stick ring stays
//  where it is laid out; 0 (default): it recentres where the thumb lands.
extern "C" void RanTouch_SetFixedStick(int on);
//  The client holds a skill picked up from the skill window: skill buttons
//  are left to the client so the drop lands in the slot.
extern "C" void RanTouch_SetSkillCarry(int carrying);

//  Talk to NPC (2026-10-04). The client shows the button while an NPC is in
//  reach; ConsumeTalk returns 1 once per press.
extern "C" void RanTouch_SetTalkButton(int show);
extern "C" int  RanTouch_ConsumeTalk(void);

//  Pick up (2026-10-20): shown only while Space would pick something up; its
//  press is still RANTOUCH_SLOT_PICKUP. The art is the PC cursor select.ani as
//  one sheet of frames, cols across, row by row.
extern "C" void RanTouch_SetPickupButton(int show);
extern "C" void RanTouch_SetPickupArt(unsigned tex, int w, int h, int frames, int cols);

//  Nearby players (2026-10-20). A balloon at the end of each near player's
//  name, placed by the client every frame as fractions of the surface (x of
//  the width, y and r of the height); a press returns that player's id once.
//  In a crowd the client shows the nearby-players button instead, and a press
//  of it returns 1 once.
extern "C" void RanTouch_SetBalloons(int n, const float *fx, const float *fy, const float *fr,
                                     const unsigned *id);
extern "C" int  RanTouch_ConsumeBalloon(unsigned *id);
extern "C" void RanTouch_SetNearButton(int show);
//  The nearby-players button's place: cx of the width, cy and r of the height.
extern "C" void RanTouch_GetNearButton(float *cx, float *cy, float *r);
extern "C" int  RanTouch_ConsumeNear(void);
//  The event scoreboard button (2026-11-05): shown on an event map, lit while
//  the scoreboard is open. Consume returns 1 once per press (the client sends F11).
extern "C" void RanTouch_SetEventButton(int show, int lit);
extern "C" int  RanTouch_ConsumeEvent(void);
