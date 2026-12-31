// A theme's moving background, described by its animation.json: small pictures
// that XShell moves about between the background and images\panels.png. Not in
// the console's XShell. See "Animation" in README.md.
#pragma once

// After the background and before anything on it. Reads the theme on first use.
void DrawAnimation(void* surface);
// The whole screen as screensaver.json has it: black, then its layers, which
// are those of animation.json.
void DrawScreensaverAnimation();
