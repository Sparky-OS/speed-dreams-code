/***************************************************************************

    file                 : stereotext.h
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
    The sentences of the 3D options and of the depth limits, in the ten languages of Sparky Stereo OS.
    "Enable 3D" is the stereo layer's wording; the display settings and the depth limits are the
    wording the edition's other stereo programs use (TORCS, DreamChess, KiCad, GRASS).
*/

#ifndef _STEREOTEXT_H_
#define _STEREOTEXT_H_

#include <stdlib.h>
#include <string.h>

#include <tgfclient.h>

/* One table for the game and its modules: each that includes this file has its own copy, so a module
   needs no new symbol of libtgfclient for it. */
static const char *gfStereoLanguages[] = {"en", "pl", "pt_BR", "fr", "de", "es", "ja", "ko", "zh_CN", "zh_TW"};
#define GF_STEREO_LANGUAGES ((int)(sizeof(gfStereoLanguages) / sizeof(gfStereoLanguages[0])))
#define GF_STEREO_LANGUAGE_EN 0
#define GF_STEREO_LANGUAGE_FR 3
#define GF_STEREO_LANGUAGE_ES 5

static const char *gfStereoTexts[GF_STEREO_LANGUAGES][GF_STEREO_T_COUNT] = {
	{"Enable 3D", "Yes", "No", "3D display settings...", "Display Settings could not be opened.",
	 "3D depth: this desktop offers no depth limits, so both eyes show the same picture",
	 "3D depth: the desktop has not delivered the depth limits yet, both eyes show the same picture for now",
	 "3D depth: this window cannot read the desktop's depth limits, so both eyes show the same picture"},
	{"Włącz 3D", "Tak", "Nie", "Ustawienia wyświetlacza 3D...", "Nie udało się otworzyć ustawień wyświetlacza.",
	 "Głębia 3D: ten pulpit nie podaje limitów głębi, więc oba oczy widzą ten sam obraz",
	 "Głębia 3D: pulpit nie przekazał jeszcze limitów głębi, na razie oba oczy widzą ten sam obraz",
	 "Głębia 3D: to okno nie może odczytać limitów głębi pulpitu, więc oba oczy widzą ten sam obraz"},
	{"Ativar 3D", "Sim", "Não", "Configurações da tela 3D...", "Não foi possível abrir as Configurações de tela.",
	 "Profundidade 3D: este desktop não oferece limites de profundidade, então os dois olhos veem a mesma imagem",
	 "Profundidade 3D: o desktop ainda não entregou os limites de profundidade, por enquanto os dois olhos veem a mesma imagem",
	 "Profundidade 3D: esta janela não consegue ler os limites de profundidade do desktop, então os dois olhos veem a mesma imagem"},
	{"Activer la 3D", "Oui", "Non", "Réglages de l'écran 3D...", "Impossible d'ouvrir les Réglages de l'écran.",
	 "Profondeur 3D : ce bureau n'offre pas de limites de profondeur, les deux yeux voient donc la même image",
	 "Profondeur 3D : le bureau n'a pas encore transmis les limites de profondeur, les deux yeux voient la même image pour l'instant",
	 "Profondeur 3D : cette fenêtre ne peut pas lire les limites de profondeur du bureau, les deux yeux voient donc la même image"},
	{"3D aktivieren", "Ja", "Nein", "3D-Anzeigeeinstellungen ...", "Die Anzeigeeinstellungen konnten nicht geöffnet werden.",
	 "3D-Tiefe: Dieser Desktop bietet keine Tiefengrenzen, deshalb sehen beide Augen dasselbe Bild",
	 "3D-Tiefe: Der Desktop hat die Tiefengrenzen noch nicht geliefert, beide Augen sehen vorerst dasselbe Bild",
	 "3D-Tiefe: Dieses Fenster kann die Tiefengrenzen des Desktops nicht lesen, deshalb sehen beide Augen dasselbe Bild"},
	{"Activar 3D", "Sí", "No", "Ajustes de la pantalla 3D...", "No se pudieron abrir los Ajustes de pantalla.",
	 "Profundidad 3D: este escritorio no ofrece límites de profundidad, así que los dos ojos ven la misma imagen",
	 "Profundidad 3D: el escritorio aún no ha entregado los límites de profundidad, por ahora los dos ojos ven la misma imagen",
	 "Profundidad 3D: esta ventana no puede leer los límites de profundidad del escritorio, así que los dos ojos ven la misma imagen"},
	{"3D を有効にする", "はい", "いいえ", "3D ディスプレイの設定...", "ディスプレイ設定を開けませんでした。",
	 "3D奥行き: このデスクトップは奥行きの上限を提供しないため、両目に同じ画像を表示します",
	 "3D奥行き: デスクトップがまだ奥行きの上限を渡していないため、今は両目に同じ画像を表示します",
	 "3D奥行き: このウィンドウはデスクトップの奥行きの上限を読み取れないため、両目に同じ画像を表示します"},
	{"3D 사용", "예", "아니요", "3D 디스플레이 설정...", "디스플레이 설정을 열 수 없습니다.",
	 "3D 깊이: 이 데스크톱은 깊이 한계를 제공하지 않아 두 눈에 같은 화면을 보여 줍니다",
	 "3D 깊이: 데스크톱이 아직 깊이 한계를 전달하지 않아 지금은 두 눈에 같은 화면을 보여 줍니다",
	 "3D 깊이: 이 창은 데스크톱의 깊이 한계를 읽을 수 없어 두 눈에 같은 화면을 보여 줍니다"},
	{"启用 3D", "是", "否", "3D 显示设置...", "无法打开显示设置。",
	 "3D 深度：此桌面未提供深度限制，因此两眼显示相同的画面",
	 "3D 深度：桌面尚未提供深度限制，暂时两眼显示相同的画面",
	 "3D 深度：此窗口无法读取桌面的深度限制，因此两眼显示相同的画面"},
	{"啟用 3D", "是", "否", "3D 顯示設定...", "無法開啟顯示設定。",
	 "3D 深度：此桌面未提供深度限制，因此兩眼顯示相同的畫面",
	 "3D 深度：桌面尚未提供深度限制，暫時兩眼顯示相同的畫面",
	 "3D 深度：此視窗無法讀取桌面的深度限制，因此兩眼顯示相同的畫面"},
};

/* The session's language: the first entry of LANGUAGE, then LC_ALL, LC_MESSAGES and LANG; for each the whole
   language and territory, then the bare language, then English (the edition's lookup order). */
static inline int
gfStereoSessionLanguage(void)
{
	const char *names[] = {getenv("LANGUAGE"), getenv("LC_ALL"), getenv("LC_MESSAGES"), getenv("LANG")};
	for (unsigned n = 0; n < sizeof(names) / sizeof(names[0]); n++) {
		const char *name = names[n];
		if (name == NULL || name[0] == '\0' || !strcmp(name, "C") || !strncmp(name, "C.", 2) || !strcmp(name, "POSIX")) {
			continue;
		}
		char tag[16];
		size_t len = strcspn(name, ":.@");
		if (len == 0 || len >= sizeof(tag)) {
			continue;
		}
		memcpy(tag, name, len);
		tag[len] = '\0';
		for (int i = 0; i < GF_STEREO_LANGUAGES; i++) {
			if (!strcmp(tag, gfStereoLanguages[i])) {
				return i;
			}
		}
		size_t bare = strcspn(tag, "_");
		for (int i = 0; i < GF_STEREO_LANGUAGES; i++) {
			if (strlen(gfStereoLanguages[i]) >= bare && !strncmp(tag, gfStereoLanguages[i], bare)
			    && (gfStereoLanguages[i][bare] == '\0' || gfStereoLanguages[i][bare] == '_')) {
				return i;
			}
		}
		return GF_STEREO_LANGUAGE_EN;
	}
	return GF_STEREO_LANGUAGE_EN;
}

/* The person's language for these sentences. The game has a language of its own (its first start and Options,
   Language, kept in config/language.xml with the game's codes): French and Spanish are among the edition's ten,
   so they are taken. The game's English is also what it shows for every language it lacks (its first start
   saves it for everyone who accepts the screen), so English, any other choice of the game, or none, takes the
   session's language, as the edition's other programs do. */
static inline int
gfStereoFindLanguage(const char *gameLanguage)
{
	if (gameLanguage != NULL) {
		if (!strcmp(gameLanguage, "fra")) {
			return GF_STEREO_LANGUAGE_FR;
		}
		if (!strcmp(gameLanguage, "spa")) {
			return GF_STEREO_LANGUAGE_ES;
		}
	}
	return gfStereoSessionLanguage();
}

/* True for the languages whose sentences need a CJK face (the game's fonts hold Latin and Cyrillic only). */
static inline bool
gfStereoLanguageIsCJK(int language)
{
	return language >= 6;
}

/* The face of Noto Sans CJK (fonts-noto-cjk) that draws the language in its own regional forms. */
static inline const char *
gfStereoCJKFace(int language)
{
	static const char *faces[] = {"JP", "KR", "SC", "TC"};
	return language >= 6 && language < GF_STEREO_LANGUAGES ? faces[language - 6] : "JP";
}

#endif /* _STEREOTEXT_H_ */
