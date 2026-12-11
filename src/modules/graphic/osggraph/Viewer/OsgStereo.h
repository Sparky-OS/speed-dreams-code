/***************************************************************************

    file                 : OsgStereo.h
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

#ifndef _OSGSTEREO_H_
#define _OSGSTEREO_H_

// Declarations only: osgText's headers would meet car.h's member macros (_normal) in the car module.
namespace osg { class Camera; }
namespace osgText { class Text; }
namespace osgViewer { class Viewer; }

/* The race in two eyes when the game's window has a stereo drawable ("Enable 3D" in Options, Display):
   OpenSceneGraph's own quad-buffer pair (parallel cameras, an off-axis projection), its eye separation and
   screen plane fitted each frame to the person's depth limits, read through libstereo-declare on the
   game's X11 window. The 2D parts (the HUD, the rear-view mirror) are the same picture in both eyes. */
class SDStereo
{
public:
    SDStereo();
    ~SDStereo();

    /* After the viewer and its cameras are made, before realize(). */
    void init(osgViewer::Viewer *viewer, osg::Camera *hudCamera, int width, int height);

    /* Before each frame: the limits (four times a second), the fit from the last frame's depth, the told
       sentence; mirror is the rear-view mirror's camera (its pixels are not the scene's depth). */
    void update(osg::Camera *mirror);

    bool active() const { return _active; }

    struct Fit;

private:
    void tell(int text);

    bool _active;
    int _width, _height;
    osgViewer::Viewer *_viewer;
    osgText::Text *_message; // referenced while held
    double _messageAt;
    int _limitsState;
    double _limitsReadAt;
    double _since;
    bool _toldWaiting;
    double _sunk, _popped;
    Fit *_fit;
};

#endif /* _OSGSTEREO_H_ */
