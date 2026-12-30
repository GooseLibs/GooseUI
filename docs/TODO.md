# The Useability v2 update

After some useage with the UI, I have determined some features I dislike now that I actually am able to use it.
The goal with this is to fix these issue, hopefully the last major rewrite before 1.0.0. Past this point it will
be used with what I initally made it for, JACE (JustAnotherCodeEditor) and the primary lib for GooseDesktop and GDS (Goose Display Server).

For Now the goal is to get in a state for my bank management app because my bank is, infact stupid and cant make a app that cant display my account status right. Along side a tool for manageing global themes

---

### Priority
- Splitting platform directory into multiple files (Ie, wayland_window, wayland_decoration, etc)
- Global/local theme management
- Improved styleing (More then just setting color, this goes along with theme management)
- Developer controled eventLoop (No more loop::run)
    - Note: While the developer will have access to loop, the window processing is the same, just allows them to do things per-tick (ie, update language server)
- Improving the rendering to allow for more stylzied widgets
- Reduce the namespace spam
- Fix various graphic bugs in rendering, mostly found in X11

### Secondary
- Seperate companion application for management the global system theme (For GooseUI)
- Modules (native pop-ups such as; fileDialog, notification, etc)

``` 
Note: Vulkan implimentation has been pushed back indefinantly, as it just not worth 
it currently 
```