#define _CRT_SECURE_NO_WARNINGS

#include "scene_menu_object.h"
#include "utility.h"
#include <allegro5/allegro_primitives.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


//=========BUTTON============//
Button button_create(float x, float y, float w, float h, const char* default_image_path, const char* hovered_image_path){

	Button button;
	memset(&button, 0, sizeof(Button));

	button.default_img = load_bitmap(default_image_path);
	if (hovered_image_path) {
		button.hovered_img = load_bitmap(hovered_image_path);
	}

	if (!button.default_img) {
		game_log("failed loading button image!");
	}

	button.body.x = x;
	button.body.y = y;
	button.body.w = w;
	button.body.h = h;

	return button;
}

void drawButton(Button button) {
	ALLEGRO_BITMAP* _img = button.hovered_img ? button.hovered ? button.hovered_img :
                            button.default_img : button.default_img;
	al_draw_scaled_bitmap(
		_img,
		0, 0,
		al_get_bitmap_width(_img), al_get_bitmap_height(_img),
		button.body.x, button.body.y,
		button.body.w, button.body.h, 0
	);
}

bool buttonHover(Button button, int mouse_x, int mouse_y) {
	// TODO-HACKATHON 3-6: Check if mouse is hovering on the button
	//	Uncomment and fill the code below
	return pnt_in_rect(mouse_x, mouse_y, button.body);
	return false;
}
//=========CHECKBOX============//
Cbox cbox_create(float x, float y, float w, float h, const char* default_image_path, const char* hovered_image_path, const char* checked_image_path){
    Cbox cbox;
    memset(&cbox, 0, sizeof(cbox));
    
    cbox.unchecked_img = load_bitmap(default_image_path);
    //for when mouse hovers above the cbox
    if (hovered_image_path) {
        cbox.hovered_img = load_bitmap(hovered_image_path);
    }
    //for when it checks the image
    if (checked_image_path){
        cbox.checked_img = load_bitmap(checked_image_path);
    }

    cbox.body.x = x;
    cbox.body.y = y;
    cbox.body.w = w;
    cbox.body.h = h;

    return cbox;
}

void drawCbox(Cbox cbox){
    //cbox.hovered ? cbox.hovered_img: cbox.isChecked ? cbox.checked_img : cbox.unchecked_img;
    game_log("Is Checked: %d", cbox.isChecked);
    ALLEGRO_BITMAP* _img = cbox.isChecked ? cbox.checked_img : cbox.unchecked_img;
    al_draw_scaled_bitmap(
        _img,
        0, 0,
        al_get_bitmap_width(_img), al_get_bitmap_height(_img),
                          cbox.body.x, cbox.body.y,
                          cbox.body.w, cbox.body.h, 0
    );
}
bool cboxHover(Cbox cbox, int mouse_x, int mouse_y){
    // TODO-HACKATHON 3-6: Check if mouse is hovering on the button
    //    Uncomment and fill the code below
    return pnt_in_rect(mouse_x, mouse_y, cbox.body);
    return false;
}


