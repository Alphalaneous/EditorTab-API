# 3.0.4
- Add `alpha::editor_tabs::getCreateObjects(geode::ZStringView tabId)` and `alpha::editor_tabs::getAllCreateObjects()`

# 3.0.3
- Add `alpha::editor_tabs::forceEditButtonWidth(std::optional<float> width)` to force the width of the edit buttons to a specific value

# 3.0.2
- Fix recursion of UpdateTabSizeEvent and UpdateTabUIEvent if you set the size within the event itself
- Fix a bug that would cause the clicks to be offset when switching between legacy and new move menus
- Fix repeatedly unhiding a tab causing more of those tab's toggles to appear

# 3.0.1
- Fix tabs added and then hidden before init not being hidden properly

# 3.0.0
- Fix editor opening to blank tab if the existing tab you were on no longer exists
- Fixed tab menu's visibility when removing a tab when there are only 2 tabs on a mode
- Fixed tab menu's visibility when adding a tab when there is only 1 tab on a mode
- Fix Prev and Next Build Tab keybinds not working as expected
- Add Mode::previousTab and Mode::nextTab to the API
- Added the ability to hide a Tab without actually removing it from a Mode
  - void Tab::setHidden(bool hide);
  - bool Tab::isHidden();

# 3.0.0-beta.9
- Fix broken 0 item EditButtonBars

# 3.0.0-beta.8
- Add EditorTab::removeItemsByObjectIDs

# 3.0.0-beta.7
- Rebuild against updated bindings

# 3.0.0-beta.6
- Fix Dpad menu crash

# 3.0.0-beta.5
- Fix m_selectedMode not being set properly

# 3.0.0-beta.4
- Fix the edit buttons layout not updating when the button widths are restored
- Fix a crash when adding and deleting custom items

# 3.0.0-beta.3
- Fix safe area on iOS

# 3.0.0-beta.2
- Add back iOS support
- Maybe fix a crash on Android

# 3.0.0-beta.1
- Rewrite the mod for 2.209
- Currently iOS is not supported

# 2.1.13
- Fix toolbar scale

# 2.1.12
- Stop relying on m_toolbarHeight

# 2.1.11
- Fix build tab togglers not being added to m_tabsArray
- Fix switchTab not calling the toggle callback

# 2.1.10
- Fix a bug where the create tabs would cause misaligned buttons when clicking on objects in the editor.

# 2.1.9
- Fix a bug where the edit menu would switch pages when free rotate was enabled, and also hide the buttons and misalign buttons.

# 2.1.8
- Fix the BetterEdit custom move menu disappearing

# 2.1.7
- Fix another BetterEdit bug

# 2.1.6
- Fix scaling issues
- Add updateTabMenu in the api, to force it to update in case you change its scale or size or something
- Fix arrow menu showing during playtest or UI being hidden
- Fix tabs reappearing under certain conditions where the UI should be hidden
- Make EditButtonBar top aligned rather than center aligned to match vanilla when the menu height is less than the EditButtonBar height

# 2.1.5
- Fix jumping pages when placing objects
- Fix grid size not updating properly when switching modes

# 2.1.4
- Fix incompat with Clickable Dots in the editor

# 2.1.3
- Hotfix for BetterEdit Edit Menu breaking

# 2.1.2
- Fix mods only being allowed one tab/mode callback
- Fix those callbacks being called inconsistently

# 2.1.1
- Fix a crash

# 2.1.0
- Fix clicking on objects not bringing you to the right page in the build menu.
- Added indexForTab, idForTab, idForTabIndex, and tabForIndex

# 2.0.13
- Fix a bug where dragging with free move made the edit tabs show up in the wrong tab.

# 2.0.12
- Add `alphalaneous.editortab_api/disable-rewrite` user flag

# 2.0.11
- Fixes

# 2.0.10
- Reimplement the dots myself

# 2.0.9
- Remove BoomScrollLayer::updateDots hook again for mac and ios

# 2.0.8
- Bug fixes

# 2.0.7
- Fix some touch bugs hopefully 
- Slight performance improvements

# 2.0.6
- Allow creating tabs at any time before init
- Hardcode fix for BetterEdit's custom edit tab

# 2.0.5
- Just remove the nice looking dots for iOS too

# 2.0.4
- Many Bug Fixes
- General Recursion fix
- BetterEdit Recursion fix

# 2.0.3
- Fixes
- Add changeModeSprites API
- Add addModeSwitchCallback and addTabSwitchCallback

# 2.0.2
- Add ability to get all tabs

# 2.0.1
- Remove better dots on MacOS cuz it caused unexplainable crashes

# 2.0.0
- Move out of alpha

# 2.0.0-alpha.2
- Geode Alpha 2 support
- Bug Fixes

# 2.0.0-alpha.1
- Rewrite the whole thing
- Make the api more sane
- Custom Modes
- Rewrote a lot of EditButtonBar
  - Performance gains by removing invisible pages! (~40% FPS increase compared to vanilla on my PC)
  - Better page dots
- Bug fixes
- Pagination

# 1.1.0-beta.1
- 2.2081 Support

# 1.0.19
- If you have a bug report, please be normal, don't spam ping me, make a post or a bug report on the GitHub repo for the mod. Easy right? Apparently not.
- Fixed a bug with tab visibility.

# 1.0.18
- Fix a bug where other mods updating the buttons would reset main tab visibility

# 1.0.17
- It comes with great sadness to admit that I have failed both my fans and myself after all this time. I was once a good person, I swear! But alas, the whole world dogpiled on me and "cancelled" me for my actions. I have done something so horrid that I cannot even ask for forgiveness anymore. I mispelled the word "judgement" in my last release. I understand if you no longer wish to support me and my mods after this, but we do have to rise up against this "cancel culture". I am not a bad person, it's everyone else that is wrong. I have corrected the mistake. I love my fans so much. By the way, you should donate to my Ko-Fi to help get me out of this rut from gambling all that charity money. I need to make $150,000 fast to make up for it. Please make sure to like and subscribe! Alpha Out!

# 1.0.16
- In this release, I have fixed what would be considered a severe and complete lapse within my own judgement. I had failed to properly account for recent changes within the Geode index that allow for me to add a certain tag, the API tag. Due to my failure, I am forced by my own means to release this update to add the much needed API tag. I apologize for making such a severe mistake and I will ensure that I do better in the future. Thank you for listening and following along with my journey through this. I have started therapy and will strive to better myself. 

# 1.0.15
- iOS Jitless Support
- New icon

# 1.0.14
- iOS support

# 1.0.13
- Fix a crash

# 1.0.12
- Fix a bug with invisible tabs

# 1.0.11
- Add tags

# 1.0.10
- Resolve issue with page preserving
- Performance improvements

# 1.0.9
- Set EditButtonBars to -1 index

# 1.0.8
- Android32 fix

# 1.0.7
- Fix hook prio

# 1.0.6
- 2.2074 support

# 1.0.5
- Fix scaling

# 1.0.4
- Fix EditButtonBar alignment bug

# 1.0.3
- Fix Custom Objects Tab

# 1.0.2
- Fix EditButtonBars

# 1.0.1
- Fix BoomScrollLayer positioning

# 1.0.0
- Adding tab icons is better if they are the same icon!
- Out of beta and now officially feature complete

# 1.0.0-beta.3
- Keybinds for switching between tabs works now:
 - Custom Nodes are no longer invisible when using keybinds
 - Edit and Delete mods now support keybinds for switching tabs

# 1.0.0-beta.2
- Fix a bug relating to Pages API

# 1.0.0-beta.1
- Fix tab positioning again
- Fix non EditButtonBars crashing on pause
- Fix missing menu when there is no node IDs, causing overlapping buttons on the build tab
- Fix non EditButtonBars not scaling when BetterEdit scaling is used
- Non EditButtonBars should now properly change visibility always

# 1.0.0-alpha.21
- Fix tab positioning again

# 1.0.0-alpha.20
- Fix tab positioning again

# 1.0.0-alpha.19
- Fix tab positioning again

# 1.0.0-alpha.18
- Fix Positioning of arrows until BetterEdit fixes it

# 1.0.0-alpha.17
- Fix pausing showing first edit tab (hopefully, can't reproduce myself but has been reported)

# 1.0.0-alpha.16
- Fix tab height again (darn hook prio)

# 1.0.0-alpha.15
- Fix navigation buttons being invisible

# 1.0.0-alpha.14
- Fix navigation button positions

# 1.0.0-alpha.13
- Fix tab menu Y position

# 1.0.0-alpha.12
- Unstupid something

# 1.0.0-alpha.11
- Introduce non-registry based tab adding

# 1.0.0-alpha.10
- Fix positioning if Node IDs is disabled (why)
- Fix toggleMode hook prio

# 1.0.0-alpha.9
- Preemptively fix positioning issues for potential BetterEdit changes

# 1.0.0-alpha.8
- Fix another BetterEdit scaling bug
- Fix misalignment when BetterEdit isn't installed
- Fix vanilla bug where build tabs aren't centered :3

# 1.0.0-alpha.7
- You'd have never guessed that a memory leak slipped through, but it did, and has been fixed!

# 1.0.0-alpha.6
- Fixed a bug where BetterEdit recenters all EditButtonBars, solution: do the same thing when I need to

# 1.0.0-alpha.5
- Fixed a bug where params are different on nightly geode, so the tab BG was wrong

# 1.0.0-alpha.4
- Fix a crash where BetterEdit expects an EditButtonBar to have children

# 1.0.0-alpha.3
- Add ability to add tabs to Edit and Delete categories, no more EditButtonBar requirement, just add and modify a node instead if you want :P

# 1.0.0-alpha.2
- Unstupid a piece of code

# 1.0.0-alpha.1
- Initial Release
