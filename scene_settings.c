// TODO-HACKATHON 3-9: Create scene_settings.h and scene_settings.c.
// No need to do anything for this part. We've already done it for
// you, so this 2 files is like the default scene template.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "scene_menu_object.h"
#include "scene_menu.h"
#include "scene_game.h"
#include "utility.h"
#include "shared.h"
#include "scene_settings.h"
#include "scene_settings.h"
#include "pacman_obj.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>

// Variables and functions with 'static' prefix at the top level of a
// source file is only accessible in that file ("file scope", also
// known as "internal linkage"). If other files has the same variable
// name, they'll be different variables.

/* Define your static vars / function prototypes below. */

// TODO-IF: More variables and functions that will only be accessed
// inside this scene. They should all have the 'static' prefix.
//button hover
extern int chooseFighter;
static Cbox cbox_music, cbox_sfx;
static ALLEGRO_BITMAP* char1;
static ALLEGRO_BITMAP* char2;
static Button selectChar1;
static Button selectChar2;
static ALLEGRO_BITMAP* chardesc1;
static ALLEGRO_BITMAP* chardesc2;
static int chardescW1;
static int chardescH1;
static int chardescW2;
static int chardescH2;
int descAppear1 = 0;
int descAppear2 = 0;

int x = 200;
int y = 500;
int charSize = 100;

static void draw(void ){
    al_clear_to_color(al_map_rgb(0, 0, 0));
    //SETTINGS
    al_draw_text(
                 menuFont,
                 al_map_rgb(255, 255, 255),
                 SCREEN_W/2,
                 SCREEN_H - 750,
                 ALLEGRO_ALIGN_CENTER,
                 "<============== SETTINGS ==============>"
                 );
    //BACK TO MENU
    al_draw_text(
                 menuFont,
                 al_map_rgb(255, 255, 255),
                 SCREEN_W/2,
                 SCREEN_H - 100,
                 ALLEGRO_ALIGN_CENTER,
                 "<ENTER> Back to menu"
                 );
    
    //checkbox volume
    drawCbox(cbox_sfx);
    //volume text
    al_draw_text(
                 menuFont,
                 al_map_rgb(255, 255, 255),
                 SCREEN_W - 440,
                 SCREEN_H - 690,
                 ALLEGRO_ALIGN_RIGHT,
                 "GAME VOLUME: "
                 );
    //volume desc text
    if(cbox_sfx.isChecked){
        al_draw_text(
                     menuFont,
                     al_map_rgb(255, 255, 255),
                     SCREEN_W - 340,
                     SCREEN_H - 690,
                     ALLEGRO_ALIGN_LEFT,
                     "MUTED"
                     );
    }
    else{
        al_draw_text(
                     menuFont,
                     al_map_rgb(255, 255, 255),
                     SCREEN_W - 340,
                     SCREEN_H - 690,
                     ALLEGRO_ALIGN_LEFT,
                     "UNMUTED"
                     );
    }
    //CHOOSE YOUR FIGHTER
    al_draw_text(
                 menuFont,
                 al_map_rgb(255, 255, 255),
                 SCREEN_W/2,
                 SCREEN_H - 630,
                 ALLEGRO_ALIGN_CENTER,
                 "<======== CHOOSE YOUR FIGHTER! ========>"
                 );
    al_draw_text(
                 menuFont,
                 al_map_rgb(255, 255, 255),
                 SCREEN_W/2,
                 SCREEN_H - 590,
                 ALLEGRO_ALIGN_CENTER,
                 "Click to choose"
                 );
    
    //draw character buttons
    drawButton(selectChar1);
    drawButton(selectChar2);
    //draw characters
     al_draw_scaled_bitmap(char1,  0, 0, 16, 16, 160, y - 125, charSize, charSize, 0);
     al_draw_scaled_bitmap(char2, 0, 0, 16, 16, 530, y - 135, charSize, charSize, 0);
    
    //"chosen" text
    if(chooseFighter == 1){
        al_draw_text(
                     menuFont,
                     al_map_rgb(219,133,28),
                     210,
                     470,
                     ALLEGRO_ALIGN_CENTER,
                     "Selected!"
                     );
    }
    
    if(chooseFighter == 2){
        al_draw_text(
                     menuFont,
                     al_map_rgb(219,133,28),
                     580,
                     470,
                     ALLEGRO_ALIGN_CENTER,
                     "Selected!"
                     );
    }
    
    //dropdown
    if(descAppear1 == 1){
        const float scaledesc1 = 0.833;
        al_draw_scaled_bitmap(
            chardesc1,
            0, 0,
            chardescW1, chardescH1,
            70, 510,
            chardescW1*scaledesc1, chardescH1*scaledesc1,
            0
        );
    }
    if(descAppear2 == 1){
        const float scaledesc2 = 0.833;
        al_draw_scaled_bitmap(
            chardesc2,
            0, 0,
            chardescW2, chardescH2,
            430, 510,
            chardescW1*scaledesc2, chardescH1*scaledesc2,
            0
        );
    }
}

static void on_key_down(int keycode) {
	switch (keycode){
		case ALLEGRO_KEY_ENTER:
			game_change_scene(scene_menu_create());
			break;
		default:
			break;
	}
}

static void init(void){
    //cbox_create(x-coordinate, y-coordinate, 50, 50, "Assets/checkbox0.png", "Assets/checkbox0.png", "Assets/checkbox1.png");
    cbox_sfx = cbox_create(400, 100, 40, 40, "Assets/checkbox0.png", "Assets/checkbox0.png", "Assets/checkbox1.png");
    cbox_sfx.isChecked = effect_volume == 0;
    
    
//======character selection======//
    //int temp_screen_w_settings = SCREEN_W / 2;
    selectChar1 = button_create(70, 250, 300, 100, "Assets/charselect1.png", "Assets/charselect1_hovered.png");
    selectChar2 = button_create(430, 250, 300, 100, "Assets/charselect2.png", "Assets/charselect2_hovered.png");
    
   
    //stop_bgm(settingsBGM);
    //settingsBGM = play_bgm(settingsMusic, music_volume);
    char1 = load_bitmap("Assets/minmin_move.png");
    char2 = load_bitmap("Assets/kitkat_move.png");
    
    //===DROPDOWN STUFF===//
    chardesc1 = load_bitmap("Assets/chardesc1.png");
    chardescW1 = al_get_bitmap_width(chardesc1);
    chardescH1 = al_get_bitmap_height(chardesc1);
    
    chardesc2 = load_bitmap("Assets/chardesc2.png");
    chardescW2 = al_get_bitmap_width(chardesc2);
    chardescH2 = al_get_bitmap_height(chardesc2);
}

static void on_mouse_move(int a, int mouse_x, int mouse_y, int f){
    //game_log("mouse moving");
    cbox_sfx.hovered = cboxHover(cbox_sfx, mouse_x, mouse_y);
    selectChar1.hovered = buttonHover(selectChar1, mouse_x, mouse_y);
    selectChar2.hovered = buttonHover(selectChar2, mouse_x, mouse_y);
    if(selectChar1.hovered){
        descAppear1 = 1;
    } else descAppear1 = 0;
    if(selectChar2.hovered){
        descAppear2 = 1;
    } else descAppear2 = 0;
}

static void on_mouse_down(){
    //game_log("Mouse Down");
    // if (btnCheckbox.hovered)
    //   game_change_scene(scene_settings_create());
    //}
    if (cbox_sfx.hovered){
        //Create on click event of the checkbox
        //toggleCheckBox(cbox_sfx, true);
        cbox_sfx.isChecked = !cbox_sfx.isChecked;
        if (cbox_sfx.isChecked){
            effect_volume = 0;
            //music_volume = 0;
        }
        else{
            effect_volume = 1;
            //music_volume = 1;
        }
    }
    
    if(selectChar1.hovered){
        chooseFighter = 1;
    }
    if(selectChar2.hovered){
        chooseFighter = 2;
    }
}

// The only function that is shared across files.
Scene scene_settings_create(void) {
	Scene scene;
	memset(&scene, 0, sizeof(Scene));
	scene.name = "Settings";
	scene.draw = &draw;
    scene.initialize = &init;
	scene.on_key_down = &on_key_down;
    scene.on_mouse_move = &on_mouse_move;
    scene.on_mouse_down = &on_mouse_down;
	// TODO-IF: Register more event callback functions such as keyboard, mouse, ...
	game_log("Settings scene created");
	return scene;
}

//DESTROOOOY
static void settings_destroy(void){
    al_destroy_bitmap(char1);
    al_destroy_bitmap(char2);
    al_destroy_bitmap(chardesc1);
    al_destroy_bitmap(chardesc2);
}
//=======================================================
// TODO-Graphical_Widget:
// Just suggestions, you can create your own usage.
	// Selecting BGM:
	// 1. Declare global variables for storing the BGM. (see `shared.h`, `shared.c`)
	// 2. Load the BGM in `shared.c`.
	// 3. Create dropdown menu for selecting BGM in setting scene, involving `scene_settings.c` and `scene_setting.h.
	// 4. Switch and play the BGM if the corresponding option is selected.

	// Adjusting Volume:
	// 1. Declare global variables for storing the volume. (see `shared.h`, `shared.c`)
	// 2. Create a slider for adjusting volume in setting scene, involving `scene_settings.c` and `scene_setting.h.
		// 2.1. You may use checkbox to switch between mute and unmute.
	// 3. Adjust the volume and play when the button is pressed.

	// Selecting Map:
	// 1. Preload the map to `shared.c`.
	// 2. Create buttons(or dropdown menu) for selecting map in setting scene, involving `scene_settings.c` and `scene_setting.h.
		// 2.1. For player experience, you may also create another scene between menu scene and game scene for selecting map.
	// 3. Create buttons(or dropdown menu) for selecting map in setting scene, involving `scene_settings.c` and `scene_setting.h.
	// 4. Switch and draw the map if the corresponding option is selected.
		// 4.1. Suggestions: You may use `al_draw_bitmap` to draw the map for previewing. 
							// But the map is too large to be drawn in original size. 
							// You might want to modify the function to allow scaling.
