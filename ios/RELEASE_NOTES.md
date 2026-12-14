<!--
  The GitHub release text for a release run of .github/workflows/ios.yml: a
  manual run of branch ios with "release" set to a tag such as ios-v0.1
  (gh workflow run ios.yml --ref ios -f release=ios-v0.1). The run stops
  before building unless this file has a "### What's in <tag>" heading line
  for that tag, written exactly like that and on a line of its own. A '-' in
  the version after "ios-" (ios-v0.1-beta1) makes a prerelease; without one
  the release is marked as the latest release. Links must be absolute:
  relative links don't resolve on a release page. Keep each paragraph and
  list item on one line: a release page turns every line break into a
  visible one. The owner must see a preview (phone and desktop widths) and
  say "Publish ios-v0.1" before the release run.
-->

**Keen for iOS v0.1**: an unofficial iPhone and iPad build of [Commander Genius](https://gitlab.com/Dringgstein/Commander-Genius), the open-source engine for the Commander Keen games, playing *Commander Keen 1 to 6* and *Keen Dreams* with on-screen touch controls made for them.

**You need the games' own DOS files; none are included.** *Commander Keen* on [Steam](https://store.steampowered.com/app/9180/) or the *Commander Keen Complete Pack* on [GOG](https://www.gog.com/en/game/commander_keen_complete_pack) has Keen 1 to 5. Keen 6 and Keen Dreams need their original DOS files (Keen Dreams v1.13 or v1.93). The shareware episodes of Keen 1 and Keen 4 are free and work too. You copy each game's folder from your computer onto your iPhone (see *Install*).

**New here?** *Known limitations*, *Requirements* and *Install* are near the bottom of this page, just above the download.

### What's in ios-v0.1

The first numbered release. Everything here is new:

- **Seven games in one app:** *Invasion of the Vorticons* (Keen 1 to 3), *Goodbye, Galaxy!* (Keen 4 and 5), *Aliens Ate My Babysitter!* (Keen 6) and *Keen Dreams*, with their music and sound. Copy in the ones you have and pick one from the game list.
- **Keen Dreams v1.93 now starts.** Commander Genius only knew v1.13; the last DOS release, v1.93, stopped with "Bad shifts number". Both work now.
- **Touch controls made for Keen:** a move stick under your left thumb (up goes through doors, up and down look), and JUMP, POGO and FIRE under your right thumb. In Keen Dreams FIRE is THROW (flower power) and there's no pogo stick.
- **STATUS** opens the status screen (Keen 4 to 6's wrist computer); the stick and JUMP work it.
- **SAVE and LOAD:** a tap opens the game's own save or load menu; a short hold quick saves or quick loads (Keen 1 to 6; in Keen Dreams, save from its menu).
- **Menus, the game list and Keen Dreams' screens by touch:** tap to choose, drag the game list to scroll.
- **The cheat** (`sithewok`, typed with the keyboard in MENU's tray): every item, key and ammo, and invincible. Add `noclip` to walk through walls, `jump` for endless jumps, `off` to end it.
- **An FPS readout, see-through buttons (BUTTONS) and a build stamp** in MENU's tray, so you can tell which build you have.

**This is the first release, so it has had little testing:** see *Known limitations*.

---

### How to play: every control explained

The touch controls appear while you're playing a level or walking the map, and hide in the menus, the game list and the title screens (there you just tap, as you'd click with a mouse). The game runs in landscape, either way round.

Where everything is (on a phone, turn it sideways to see the whole picture):

```
                                    FPS  STATUS  SAVE  LOAD  MENU
                                 [FPS][BUTTONS][keyboard]
                                 (MENU's tray, while it's open)

                                                     POGO
                                               JUMP
     ( o )  move stick: appears                      FIRE
            where your left thumb lands
```

Exact positions shift a little to fit your screen and the camera cutout. The games' own score and lives stay at the top left, clear of the buttons.

#### Moving

- **Move:** put your left thumb down anywhere on the left side: the stick appears under it. Push left or right to walk. Push up to go through a door or look up, down to look down.
- **On the map,** the stick walks Keen in any direction; JUMP enters a level.

#### Buttons

- **JUMP:** jumps, as high as you hold it. **POGO:** gets on and off the pogo stick (Keen 1 to 6, once you have it). **FIRE:** shoots the raygun or neural stunner (in Keen 4 to 6, push the stick up or down while firing to shoot that way). In Keen Dreams it's **THROW**, for flower power.
- **STATUS:** the status screen. In Keen 4 to 6 that's the wrist computer: the stick and JUMP work its pages.
- **SAVE / LOAD:** a tap opens the game's save or load menu. Hold for a moment (a ring fills) to quick save or quick load instead. Sliding your thumb off cancels. Keen Dreams has no SAVE or LOAD buttons: save and load from its menu (MENU).
- **MENU:** a tap opens the game's menu (new game, save, load, options, quit). Hold it for the tray.

#### MENU's tray

- **FPS:** shows or hides the frame rate readout.
- **BUTTONS:** how see-through the buttons are, from 15% to 100% (65% to start with). A tap steps it. Remembered.
- **Keyboard:** opens the iPhone keyboard. Type `sithewok` and Return for the cheat (below).
- Under the tray, a small build stamp (such as *build 11 · Dec 14*).

#### The cheat (`sithewok`)

Open the keyboard from MENU's tray and type:

- `sithewok`: every item, key and ammo (in Keen 1 to 3 also the pogo stick and 5 lives), and Keen can't be hurt.
- `sithewok noclip`: walk through walls, on and off. On the map you can walk to any level. In Keen 1 to 3 this works on the map only.
- `sithewok jump`: endless jumping, on and off (Keen 1 to 3: on the pogo).
- `sithewok off`: ends all of it. You keep the items.

The cheat doesn't work in Keen Dreams yet (it runs on different code); the app says so.

---

### Thank you

To **Gerstrong** (Gerhard Stein), who has made Commander Genius since 2008, and everyone who has worked on it: Gagster, Zilem, Pelya, Elias Oenal, Pizza2004, Eric Fry and the rest named in its [README](https://gitlab.com/Dringgstein/Commander-Genius). To **NY00123**, whose RefKeen code runs Keen Dreams inside it. And to id Software and Softdisk, who made Commander Keen.

This iOS build is unofficial and not supported by them: please report its bugs [here](https://github.com/sithewok13-dev/Commander-Genius/issues), not to Commander Genius.

### Known limitations

**Sorry about the bugs.** This is the first release and it has had little testing on a real iPhone. What we know of:

- Keen Dreams has no SAVE or LOAD buttons (save from its menu) and no cheat yet.
- Commander Genius's own extras (multiplayer with several Keens, its downloadable mods and the game store) haven't been tried on iPhone. Multiplayer is for several players on one device with game controllers, and that hasn't been tested at all.
- *Cosmo's Cosmic Adventure*, which Commander Genius also plays, hasn't been tried.
- Game controllers should work through Commander Genius's own settings, but haven't been tested.
- Keep a copy of your saves: they're in *Files > On My iPhone > Keen*.

### Requirements

- An iPhone or iPad with **iOS 15** or newer.
- The DOS files of the Keen games you want to play (see the top of this page).

### Install

The app isn't on the App Store, so you install it yourself ("sideloading"):

1. In SideStore or AltStore, add this source (*Sources*, **+**) and install **Keen** from it; updates then come by themselves: `https://raw.githubusercontent.com/sithewok13-dev/Commander-Genius/ios/packaging/ios/altstore-source.json`. Or download `Keen-ios.ipa` below and install it with Feather, Sideloadly or another signing tool.
2. Open **Keen** once. It makes its folder and says it found no games: that's expected.
3. On your computer, find each game's folder (the one with `KEEN1.EXE`, `KEEN4E.EXE`, `KDREAMS.EXE` and so on). Copy the folders into *Files > On My iPhone > Keen > games*, one folder per game (for example `games/KEEN1`, `games/KEEN4`). AirDrop, iCloud Drive or a cable all work.
4. Open Keen again and pick a game from the list.

**Folder names don't matter:** the app looks inside each folder in `games` and lists what it finds.
