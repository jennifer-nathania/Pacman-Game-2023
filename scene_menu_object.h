#ifndef MENU_OBJECT_H
#define MENU_OBJECT_H

#include "utility.h"
#include "shared.h"
#include "game.h"

typedef struct Button {
	RecArea body;
	ALLEGRO_BITMAP* default_img;
	ALLEGRO_BITMAP* hovered_img;
	bool hovered;
} Button;

Button button_create(float, float, float, float, const char*, const char*);
void drawButton(Button button);
bool buttonHover(Button, int, int);

typedef struct Cbox{
    RecArea body;
    bool isChecked;
    ALLEGRO_BITMAP* unchecked_img;
    ALLEGRO_BITMAP* hovered_img;
    ALLEGRO_BITMAP* checked_img;
    bool hovered;
} Cbox;

Cbox cbox_create(float, float, float, float, const char*, const char*, const char* checked_image_path);
void drawCbox(Cbox cbox);
bool cboxHover(Cbox, int, int);

#endif
