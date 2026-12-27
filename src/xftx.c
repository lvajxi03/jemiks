#include <X11/Xlib.h>
#include <X11/Xft/Xft.h>
#include <string.h>

int main(void) {
    Display *dpy = XOpenDisplay(NULL);
    if (!dpy) {
        return 1;
    }

    int screen = DefaultScreen(dpy);
    Window root = RootWindow(dpy, screen);
    Visual *visual = DefaultVisual(dpy, screen);
    Colormap cmap = DefaultColormap(dpy, screen);

    Window win = XCreateSimpleWindow(
        dpy, root, 100, 100, 420, 160, 1,
        BlackPixel(dpy, screen), WhitePixel(dpy, screen)
    );
    XSelectInput(dpy, win, ExposureMask | KeyPressMask);
    XMapWindow(dpy, win);

    // 1. Otwarcie czcionki (Fontconfig pattern)
    XftFont *font = XftFontOpenName(dpy, screen, "monospace:size=16");
    if (!font) {
        XDestroyWindow(dpy, win);
        XCloseDisplay(dpy);
        return 1;
    }

    // 2. Kolor tekstu (Xrender / Xft)
    XRenderColor xr_color = { .red = 0x1111, .green = 0x1111, .blue = 0x1111, .alpha = 0xffff };
    XftColor color;
    XftColorAllocValue(dpy, visual, cmap, &xr_color, &color);

    // 3. Kontekst rysowania Xft
    XftDraw *draw = XftDrawCreate(dpy, win, visual, cmap);

    const char *text = "Witaj, Xft!";
    int len = (int)strlen(text);

    // 4. Pomiar rozmiarów wyrenderowanego tekstu
    XGlyphInfo ext;
    XftTextExtentsUtf8(dpy, font, (const FcChar8 *)text, len, &ext);
    // ext.width  - szerokość bounding boxa (niekoniecznie pełny krok kursora)
    // ext.height - wysokość bounding boxa
    // ext.xOff   - przesunięcie kursora w poziomie (advance X)
    // ext.x, ext.y - offset względem punktu bazowego (x, y)

    for (;;) {
        XEvent ev;
        XNextEvent(dpy, &ev);

        if (ev.type == KeyPress) {
            break;
        }

        if (ev.type == Expose) {
            XClearWindow(dpy, win);

            // Wyśrodkowanie względem baseline (tu używamy ext.xOff oraz ascent/descent)
            int x = (420 - ext.xOff) / 2;
            int y = (160 + (font->ascent - font->descent)) / 2;

            // Opcjonalna ramka wokół zmierzonego obszaru tekstu
            XDrawRectangle(
                dpy, win, DefaultGC(dpy, screen),
                x - ext.x, y - ext.y,
                ext.width ? ext.width : 1,
                ext.height ? ext.height : 1
            );

            XftDrawStringUtf8(dpy, &color, font, x, y, (const FcChar8 *)text, len);
            XFlush(dpy);
        }
    }

    XftDrawDestroy(draw);
    XftColorFree(dpy, visual, cmap, &color);
    XftFontClose(dpy, font);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    return 0;
}
