/***************************************************************************

    file                 : OsgStereoLimits.cpp
    created              : 2026-12-11
    copyright            : (C) 2026 Daniel Campos Ramos

 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

/* The person's depth limits for the game's window, through libstereo-declare. Kept apart from the
   renderer: Xlib, which the library's header includes, defines macros (Status, None, Bool) that clash
   with other headers. The game's window is SDL's: a Wayland surface or an X11 window. */

#include <cerrno>

#include <SDL.h>
#include <SDL_syswm.h>

#include <tgfclient.h>

#include <stereo-declare.h>

/* 0 and the limits in pixels of a buffer of the given width shown at that width; -ENODATA while the
   desktop has not delivered them, -ENOTSUP when it does not offer them, another negative errno when the
   window cannot be read (not an X11 window, for example). */
int sdStereoReadLimits(int width, double *sunk, double *popped)
{
    SDL_Window *window = GfScrGetMainWindow();
    if (!window)
        return -EBADF;

    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (!SDL_GetWindowWMInfo(window, &info))
        return -EBADF;

    // SDL takes Wayland where the session has it (a two-view EGL window there), else X11 (a GLX stereo visual).
    struct stereo_depth_limits limits;
    int r;
    if (info.subsystem == SDL_SYSWM_WAYLAND)
    {
        // The library's objects go on the program's default queue, which SDL dispatches; until the
        // compositor's globals have been dispatched the answer can be "not offered".
        static struct wl_display *initialized = NULL;
        if (initialized != info.info.wl.display)
        {
            if (stereo_declare_wayland_init(info.info.wl.display, NULL) != 0)
                return -EBADF;
            initialized = info.info.wl.display;
        }
        r = stereo_depth_wayland_get_buffer_limits(info.info.wl.surface, width, width, &limits);
    }
    else if (info.subsystem == SDL_SYSWM_X11)
        r = stereo_depth_x11_get_buffer_limits(info.info.x11.display, info.info.x11.window,
                                               width, width, &limits);
    else
        return -EBADF;
    if (r == 0)
    {
        *sunk = limits.sunk;
        *popped = limits.popped;
    }
    return r;
}
