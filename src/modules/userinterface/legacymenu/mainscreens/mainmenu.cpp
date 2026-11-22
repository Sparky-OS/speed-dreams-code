/***************************************************************************

    file                 : mainmenu.cpp
    created              : Sat Mar 18 23:42:38 CET 2000
    copyright            : (C) 2000 by Eric Espie
    email                : torcs@free.fr

 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include <tgfclient.h>
#include <musicplayer.h>
#include <sound.h>
#include <notification.h>
#include <translation.h>

#include <racescreens.h>
#include <playerconfig.h>

#include "downloadsmenu.h"
#include "mainmenu.h"
#include "exitmenu.h"
#include "optionsmenu.h"
#include "creditsmenu.h"

static void *MenuHandle = 0;

static void
onPlayerConfigMenuActivate(void * /* dummy */)
{
    /* Here, we need to call OptionOptionInit each time the firing button
       is pressed, and not only once at the Main menu initialization,
       because the previous menu has to be saved (ESC, Back) and because it can be this menu,
       as well as the Raceman menu */
    GfuiScreenActivate(PlayerConfigMenuInit(MenuHandle));
}

static void
onRaceSelectMenuActivate(void * /* dummy */)
{
    GfuiScreenActivate(RmRaceSelectInit(MenuHandle));
}

//static void
//onRaceWESelectMenuActivate(void * /* dummy */)
/*{
	GfuiScreenActivate(RmRaceWESelectInit(MenuHandle));
}*/

static void
onOptionsMenuActivate(void * /* dummy */)
{
    GfuiScreenActivate(OptionsMenuInit(MenuHandle));
}

static void
onCreditsMenuActivate(void * /* dummy */)
{
    CreditsMenuActivate(MenuHandle);
}

static void
onDownloadsMenuActivate(void *)
{
    new DownloadsMenu(MenuHandle);
}

static void
onExitMenuActivate(void * /*dummy*/)
{
    GfuiScreenActivate(ExitMenuInit(MenuHandle));
}

static void
onCommunityLink(void *)
{
#if defined(_WIN32)
    system("start https://speed-dreams.net/links");
#elif defined(__linux__)
    system("xdg-open https://speed-dreams.net/links");
#elif defined(__APPLE__)
    system("open https://speed-dreams.net/links");
#endif
}

/*
 * Function
 *	MainMenuInit
 *
 * Description
 *	init the main menu
 *
 * Parameters
 *	none
 *
 * Return
 *	0 ok -1 nok
 *
 * Remarks
 *
 */

void *
MainMenuInit(bool SupportsHumanDrivers)
{
    // Initialize only once.
    if (MenuHandle)
        return MenuHandle;

    MenuHandle = GfuiScreenCreate();

    void *menuDescHdle = GfuiMenuLoad("mainmenu.xml");

    GfuiMenuCreateStaticControls(MenuHandle, menuDescHdle);

    //Add buttons and create based on xml
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "race", NULL, onRaceSelectMenuActivate);
    //GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "weekend", NULL, onRaceWESelectMenuActivate);
	if (SupportsHumanDrivers)
		GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "configure", NULL, onPlayerConfigMenuActivate);
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "options", NULL, onOptionsMenuActivate);
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "credits", NULL, onCreditsMenuActivate);
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "downloads", NULL, onDownloadsMenuActivate);
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "quit", NULL, onExitMenuActivate);

#if defined(_WIN32) | defined(__linux__) | defined(__APPLE__)
    GfuiMenuCreateButtonControl(MenuHandle, menuDescHdle, "community", NULL, onCommunityLink);
#endif

    GfuiMenuDefaultKeysAdd(MenuHandle);

    void *commonTextHdle = GfuiMenuLoad("commontext.xml");
    const char* quitGameText = GfuiGetTranslatedText(commonTextHdle, "translatable/quitgame");
    GfuiAddKey(MenuHandle, GFUIK_ESCAPE, quitGameText, NULL, onExitMenuActivate, NULL);
    GfParmReleaseHandle(commonTextHdle);

    int version = GfuiMenuCreateLabelControl(MenuHandle, menuDescHdle, "version");

    if (version >= 0)
        GfuiLabelSetText(MenuHandle, version, GfuiApp().version().c_str());

    GfParmReleaseHandle(menuDescHdle);

    void *soundCfgHandle = GfParmReadFileLocal(SND_PARAM_FILE, GFPARM_RMODE_REREAD | GFPARM_RMODE_CREAT);
    float musicVolume = GfParmGetNum(soundCfgHandle, SND_SCT_MUSIC, SND_ATT_MUSIC_VOLUME, "%", 100.0f);
    if (musicVolume > 100.0f) {
        musicVolume = 100.0f;
    }
    else if (musicVolume < 0.0f) {
        musicVolume = 0.0f;
    }
    setMusicVolume(musicVolume);
    GfParmReleaseHandle(soundCfgHandle);

    return MenuHandle;
}

/*
 * Function
 *	MainMenuRun
 *
 * Description
 *	Activate the main menu
 *
 * Parameters
 *	none
 *
 * Return
 *	0 ok -1 nok
 *
 * Remarks
 *
 */
int
MainMenuRun(void)
{
    GfuiScreenActivate(MenuHandle);

    return 0;
}
