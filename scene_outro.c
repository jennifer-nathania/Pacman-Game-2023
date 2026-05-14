//
//  scene_outro.c
//  allegro-test
//
//  Created by Jennifer Nathania Hartono on 13/01/24.
//
#include <stdlib.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include "scene_menu_object.h"
#include "scene_settings.h"
#include "scene_game.h"
#include "scene_menu.h"
#include "utility.h"
#include "shared.h"
#include "scene_outro.h"
#include <allegro5/allegro_native_dialog.h>
#include <math.h>
#include "scene_outro.h"
#include <allegro5/allegro_primitives.h>

static void draw(void);
static void on_key_down(int key_code);
static ALLEGRO_SAMPLE_ID loseBGM;

static void init(void){
    loseBGM = play_bgm(outroloseMusic, music_volume);
}

Scene scene_outro_create(void) {

    Scene outro;
    memset(&outro, 0, sizeof(Scene));
    outro.name = "Outro";
    outro.initialize = &init;
    outro.draw = &draw;
    outro.on_key_down = &on_key_down;
    // TODO-HACKATHON 3-9: Register on_mouse_down.
    // Uncomment the code below.
    
    //scene.on_mouse_down = &on_mouse_down;

    // -------------------------------------



    // TODO-IF: Register more event callback functions such as keyboard, mouse, ...
    game_log("Outro scene created");
    return outro;
}

static void draw(){
    al_draw_text(
        menuFont,
        al_map_rgb(208, 62, 25),
        SCREEN_W/2,
        SCREEN_H - 500,
        ALLEGRO_ALIGN_CENTER,
        "GAME OVER"
    );
    al_draw_text(
        menuFont,
        al_map_rgb(255, 255, 255),
        SCREEN_W/2,
        SCREEN_H - 450,
        ALLEGRO_ALIGN_CENTER,
        "Oops, better luck next time!"
    );
    al_draw_text(
        menuFont,
        al_map_rgb(255, 255, 255),
        SCREEN_W/2,
        SCREEN_H - 200,
        ALLEGRO_ALIGN_CENTER,
        "<ENTER> TO RESTART"
    );
    al_draw_text(
        menuFont,
        al_map_rgb(255, 255, 255),
        SCREEN_W/2,
        SCREEN_H - 150,
        ALLEGRO_ALIGN_CENTER,
        "<SPACE> BACK TO MENU"
    );
}

static void on_key_down(int keycode) {
    switch (keycode){
        case ALLEGRO_KEY_ENTER:
            stop_bgm(loseBGM);
            game_change_scene(scene_main_create());
            break;
        case ALLEGRO_KEY_SPACE:
            stop_bgm(loseBGM);
            game_change_scene(scene_menu_create());
            break;
        default:
            break;
    }
}
