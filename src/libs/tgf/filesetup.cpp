/***************************************************************************
                 filesetup.cpp -- Versioned settings XML files installation
                             -------------------
    created              : 2009
    author               : Mart Kelder
    web                  : http://speed-dreams.sourceforge.net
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
            Versioned settings XML files installation at run-time
    @author	Mart Kelder
    @ingroup	tgf
*/

#include "portability.h"
#include <sys/stat.h>
#include "tgf.h"
#include <fstream>
#include <string>
#include <vector>

struct version
{
    int major, minor;
};

static int getversion(void *h, struct version &v)
{
    if ((v.major = GfParmGetMajorVersion(h)) < 0)
    {
        GfLogError("GfParmGetMajorVersion failed\n");
        return -1;
    }
    else if ((v.minor = GfParmGetMinorVersion(h)) < 0)
    {
        GfLogError("GfParmGetMinorVersion failed\n");
        return -1;
    }

    return 0;
}

static bool needs_update(const struct version &src, const struct version &dst)
{
    return src.major > dst.major || src.minor > dst.minor;
}

static int update(const std::string &file)
{
    int ret = -1;
    char *dstdir = nullptr;
    std::string srcpath = std::string(GfDataDir()) + file,
        dstpath = std::string(GfLocalDir()) + file;
    const char *sp = srcpath.c_str(), *dp = dstpath.c_str();
    std::ifstream src(srcpath, std::ios::binary);
    std::ofstream dst;

    if (!src.is_open())
    {
        GfLogError("Failed to open file for reading: %s\n", sp);
        goto end;
    }
    else if (!(dstdir = GfFileGetDirName(dp)))
    {
        GfLogError("GfFileGetDirName %s failed\n", dp);
        goto end;
    }
    else if (GfDirCreate(dstdir) != GF_DIR_CREATED)
    {
        GfLogError("Failed to created directory: %s\n", dstdir);
        goto end;
    }

    dst.open(dstpath, std::ios::binary);

    if (!dst.is_open())
    {
        GfLogError("Failed to open file for writing: %s\n", dp);
        goto end;
    }

    dst << src.rdbuf();

    if (!dst.good())
    {
        GfLogError("Failed to write from %s to %s\n", sp, dp);
        goto end;
    }

    ret = 0;

end:
    free(dstdir);
    return ret;
}

// A newer shipped config/screen.xml replaces the account's whole file (see needs_update); the display
// choices the person saved in it (Options, Display) are written into the new file, so an update keeps them.
static const char *const screenFile = "config/screen.xml";
static const char *const screenSection = "Validated Screen Properties";
static const char *const screenNumKeys[] = {
    "window width", "window height", "bpp", "startup display", "maximum refresh frequency"};
static const char *const screenStrKeys[] = {
    "full-screen", "stereo-vision", "video mode detect", "video mode init"};

struct savedchoice
{
    std::string key, str;
    tdble num;
    bool isnum;
};

static void readchoices(void *h, const struct version &v, std::vector<savedchoice> &choices)
{
    // stereo-vision became a choice of Options, Display ("Enable 3D") with screen.xml 1.24; in an older file it is
    // the value the game shipped, which nobody chose, so the new file's own value stands.
    const bool stereoChosen = v.major > 1 || (v.major == 1 && v.minor >= 24);

    for (const char *key : screenNumKeys)
        if (GfParmExistsParam(h, screenSection, key))
            choices.push_back({key, "", GfParmGetNum(h, screenSection, key, nullptr, 0), true});

    for (const char *key : screenStrKeys)
        if (GfParmExistsParam(h, screenSection, key)
            && (stereoChosen || std::string(key) != "stereo-vision"))
            choices.push_back({key, GfParmGetStr(h, screenSection, key, ""), 0, false});
}

static int writechoices(const std::vector<savedchoice> &choices)
{
    void *h = GfParmReadFileLocal(screenFile, GFPARM_RMODE_STD);

    if (!h)
    {
        GfLogError("Failed to read the updated %s to keep the saved display choices\n", screenFile);
        return -1;
    }

    for (const savedchoice &c : choices)
        if (c.isnum)
            GfParmSetNum(h, screenSection, c.key.c_str(), nullptr, c.num);
        else
            GfParmSetStr(h, screenSection, c.key.c_str(), c.str.c_str());

    int ret = GfParmWriteFile(nullptr, h, "Screen");
    GfParmReleaseHandle(h);

    if (ret)
        GfLogError("Failed to write the saved display choices into %s\n", screenFile);
    else if (!choices.empty())
        GfLogInfo("Kept %zu saved display choices in the updated %s\n", choices.size(), screenFile);

    return ret ? -1 : 0;
}

static int process(const std::string &file)
{
    std::vector<savedchoice> choices;

    int ret = -1;
    const char *path = file.c_str();
    void *src = GfParmReadFile(path, GFPARM_RMODE_STD),
        *dst = GfParmReadFileLocal(path, GFPARM_RMODE_STD);
    struct version srcv, dstv;

    if (!src)
    {
        GfLogError("GfParmReadFile failed: %s\n", path);
        goto end;
    }
    else if (!dst)
    {
        GfLogInfo("%s not found on user settings, forcing update\n", path);

        if (update(file))
        {
            GfLogError("Failed to update file: %s\n", path);
            goto end;
        }
    }
    else if (getversion(src, srcv))
    {
        GfLogError("Failed to extract source version: %s\n", path);
        goto end;
    }
    else if (getversion(dst, dstv))
    {
        GfLogError("Failed to extract user version: %s\n", path);
        goto end;
    }
    else if (needs_update(srcv, dstv) )
    {
        if (file == screenFile)
        {
            // Read the person's choices, then close the old file: an open handle would be returned again
            // in place of the updated file.
            readchoices(dst, dstv, choices);
            GfParmReleaseHandle(dst);
            dst = nullptr;
        }

        if (update(path))
        {
            GfLogError("Failed to update file: %s\n", path);
            goto end;
        }

        if (file == screenFile && writechoices(choices))
            goto end;

        GfLogInfo("Updated %s from %d.%d to %d.%d\n", path,
            dstv.major, dstv.minor, srcv.major, srcv.minor);
    }

    ret = 0;

end:

    if (src)
        GfParmReleaseHandle(src);

    if (dst)
        GfParmReleaseHandle(dst);

    return ret;
}

int GfFileSetup()
{
    const char *datadir = GfDataDir();

    if (!datadir)
    {
        GfLogError("GfDataDir failed\n");
        return -1;
    }

    std::string path = std::string(datadir) + "user-files";
    std::ifstream f(path, std::ios::binary);

    if (!f.is_open())
    {
        GfLogError("Failed to open %s\n", path.c_str());
        return -1;
    }

    std::string line;

    while (std::getline(f, line))
        if (!line.empty() && process(line))
        {
            GfLogError("Failed to process line: %s\n", line.c_str());
            return -1;
        }

    return 0;
}
