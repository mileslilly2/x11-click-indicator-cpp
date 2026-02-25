#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/Xfixes.h>
#include <X11/extensions/shape.h>
#include <X11/extensions/Xrender.h>
#include <unistd.h>
#include <thread>

Display* d;
Window win;

void draw_circle(GC gc, int x, int y) {
  for (int r = 10; r < 70; r += 5) {
    XClearWindow(d, win); // clears to fully transparent *if compositor + ARGB visual*
    XDrawArc(d, win, gc, x - r, y - r, r * 2, r * 2, 0, 360 * 64);
    XFlush(d);
    usleep(10000);
  }
  XClearWindow(d, win);
  XFlush(d);
}

int main() {
  d = XOpenDisplay(nullptr);
  if (!d) return 1;

  int screen = DefaultScreen(d);
  Window root = RootWindow(d, screen);

  int width  = DisplayWidth(d, screen);
  int height = DisplayHeight(d, screen);

  // Find a 32-bit ARGB visual
  XVisualInfo tpl{};
  tpl.screen = screen;
  tpl.depth  = 32;
  tpl.c_class = TrueColor;

  int nvi = 0;
  XVisualInfo* vi = XGetVisualInfo(d, VisualScreenMask | VisualDepthMask | VisualClassMask, &tpl, &nvi);
  if (!vi || nvi == 0) return 2;

  Visual* visual = vi[0].visual;
  Colormap cmap = XCreateColormap(d, root, visual, AllocNone);

  XSetWindowAttributes attrs{};
  attrs.colormap = cmap;
  attrs.border_pixel = 0;
  attrs.background_pixel = 0;
  attrs.override_redirect = True;

  win = XCreateWindow(
    d, root,
    0, 0, width, height,
    0,
    32,
    InputOutput,
    visual,
    CWColormap | CWBorderPixel | CWBackPixel | CWOverrideRedirect,
    &attrs
  );

  XMapRaised(d, win);

  // Make overlay click-through
  XserverRegion region = XFixesCreateRegion(d, nullptr, 0);
  XFixesSetWindowShapeRegion(d, win, ShapeInput, 0, 0, region);
  XFixesDestroyRegion(d, region);

  GC gc = XCreateGC(d, win, 0, nullptr);
  XSetForeground(d, gc, 0xFFFFFFFF); // white (ARGB)
  XSetLineAttributes(d, gc, 4, LineSolid, CapRound, JoinRound);

  unsigned int prevMask = 0;

  while (true) {
    Window rr, cr;
    int rx, ry, wx, wy;
    unsigned int mask;

    XQueryPointer(d, root, &rr, &cr, &rx, &ry, &wx, &wy, &mask);

    bool leftNow  = (mask & Button1Mask);
    bool leftPrev = (prevMask & Button1Mask);

    bool rightNow  = (mask & Button3Mask);
    bool rightPrev = (prevMask & Button3Mask);

    if (leftNow && !leftPrev)  std::thread(draw_circle, gc, rx, ry).detach();
    if (rightNow && !rightPrev) std::thread(draw_circle, gc, rx, ry).detach();

    prevMask = mask;
    usleep(4000);
  }
}