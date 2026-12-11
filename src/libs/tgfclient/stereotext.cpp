/***************************************************************************

    file                 : stereotext.cpp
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

/** @file
    The 3D options' sentences in the person's language, a face that draws them when the game's fonts
    cannot (Chinese, Japanese and Korean), and the desktop's Display Settings opened from the game.
*/

#include <map>
#include <string>

#ifndef _WIN32
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

#include "tgfclient.h"
#include "gui.h"
#include "guifont.h"
#include "stereotext.h"

static int gfStereoLanguageIndex = -1;

int GfStereoLanguage(void)
{
	if (gfStereoLanguageIndex < 0)
	{
		void *param = GfParmReadFileLocal("config/language" PARAMEXT, GFPARM_RMODE_STD);
		const char *game = param ? GfParmGetStr(param, "Language", "language", nullptr) : nullptr;
		gfStereoLanguageIndex = gfStereoFindLanguage(game);
		if (param)
			GfParmReleaseHandle(param);
	}
	return gfStereoLanguageIndex;
}

const char *GfStereoText(int id)
{
	if (id < 0 || id >= GF_STEREO_T_COUNT)
		return "";
	return gfStereoTexts[GfStereoLanguage()][id];
}

/* Noto Sans CJK Bold (fonts-noto-cjk), the face of the language's region, at the line height in pixels of the
   font it stands in for; one per height. */
static GfuiFontClass *gfStereoCJKFont(int height)
{
	static std::map<int, GfuiFontClass *> fonts;
	std::map<int, GfuiFontClass *>::iterator found = fonts.find(height);
	if (found != fonts.end())
		return found->second;

	static const char *files[] = {
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc",
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"};
	const std::string family = std::string("Noto Sans CJK ") + gfStereoCJKFace(GfStereoLanguage());
	GfuiFontClass *font = nullptr;
	for (unsigned f = 0; f < sizeof(files) / sizeof(files[0]) && !font; f++)
	{
		for (long index = 0; index < 16 && !font; index++)
		{
			TTF_Font *probe = TTF_OpenFontIndex(files[f], height, index);
			if (!probe)
				break;
			const char *name = TTF_FontFaceFamilyName(probe);
			if (!name || family != name)
			{
				TTF_CloseFont(probe);
				continue;
			}
			// The same line height as the game's font.
			const int probeHeight = TTF_FontHeight(probe);
			TTF_CloseFont(probe);
			const int size = probeHeight > 0 ? height * height / probeHeight : height;
			TTF_Font *face = TTF_OpenFontIndex(files[f], size > 0 ? size : height, index);
			if (face)
				font = new GfuiFontClass(face);
		}
	}
	if (!font)
		GfLogError("3D options: no %s face in %s to draw the sentences of this language\n",
				   family.c_str(), files[0]);
	fonts[height] = font;
	return font;
}

const char *GfStereoCJKFontFile(int *index)
{
	if (!gfStereoLanguageIsCJK(GfStereoLanguage()))
		return nullptr;

	static const char *files[] = {
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc",
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"};
	const std::string family = std::string("Noto Sans CJK ") + gfStereoCJKFace(GfStereoLanguage());
	for (unsigned f = 0; f < sizeof(files) / sizeof(files[0]); f++)
	{
		for (long i = 0; i < 16; i++)
		{
			TTF_Font *probe = TTF_OpenFontIndex(files[f], 12, i);
			if (!probe)
				break;
			const char *name = TTF_FontFaceFamilyName(probe);
			const bool match = name && family == name;
			TTF_CloseFont(probe);
			if (match)
			{
				*index = (int)i;
				return files[f];
			}
		}
	}
	GfLogError("3D options: no %s face in %s to draw the sentences of this language\n",
			   family.c_str(), files[0]);
	return nullptr;
}

void GfuiStereoUseFont(void *scr, int id)
{
	if (!gfStereoLanguageIsCJK(GfStereoLanguage()))
		return;

	tGfuiObject *object = gfuiGetObject(scr, id);
	if (!object)
		return;

	tGfuiLabel *label = nullptr;
	switch (object->widget)
	{
		case GFUI_LABEL: label = &object->u.label; break;
		case GFUI_BUTTON: label = &object->u.button.label; break;
		case GFUI_COMBOBOX: label = &object->u.combobox.label; break;
		default: return;
	}
	if (!label->font)
		return;
	GfuiFontClass *cjk = gfStereoCJKFont(label->font->getLineHeight());
	if (cjk)
		label->font = cjk;
}

bool GfStereoOpenDisplaySettings(void)
{
#ifndef _WIN32
	// "3D display settings...": the desktop's Display Settings, where the screen's 3D modes and depth are,
	// in a process of its own (two forks, so no child is left for the game to wait for).
	static const char *programs[] = {"systemsettings", "kcmshell6"};
	for (unsigned p = 0; p < sizeof(programs) / sizeof(programs[0]); p++)
	{
		char *argv[] = {(char *)programs[p], (char *)"kcm_kscreen", nullptr};
		int fds[2], started = 0;
		if (pipe(fds))
			return false;
		pid_t child = fork();
		if (child < 0)
		{
			close(fds[0]);
			close(fds[1]);
			return false;
		}
		if (child == 0)
		{
			pid_t grandchild;
			close(fds[0]);
			setsid();
			int ok = posix_spawnp(&grandchild, programs[p], nullptr, nullptr, argv, environ) == 0;
			if (write(fds[1], &ok, sizeof(ok)) != sizeof(ok))
				_exit(1);
			_exit(0);
		}
		close(fds[1]);
		if (read(fds[0], &started, sizeof(started)) != sizeof(started))
			started = 0;
		close(fds[0]);
		waitpid(child, nullptr, 0);
		if (started)
		{
			GfLogInfo("3D options: opened %s kcm_kscreen\n", programs[p]);
			return true;
		}
	}
	GfLogError("3D options: neither systemsettings nor kcmshell6 could be started\n");
#endif
	return false;
}
