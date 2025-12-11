#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_colors.h"
#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sprite_actions.h"

#include "bn_regular_bg_items_gba_sp.h"
#include "bn_regular_bg_items_dialga.h"
#include "bn_sprite_items_up_button.h"
#include "bn_sprite_items_left_button.h"
#include "bn_sprite_items_right_button.h"
#include "bn_sprite_items_down_button.h"
#include "bn_sprite_items_b_button.h"
#include "bn_sprite_items_a_button.h"
#include "bn_sprite_items_r_button.h"
#include "bn_sprite_items_select_button.h"
#include "bn_sprite_items_start_select_button.h"
#include "bn_sprite_items_light.h"

#include "bn_music_actions.h"
#include "bn_sound_actions.h"
#include "bn_music_items.h"

//vedi se e perchè usare namespace
namespace
{
 void button_activation(bn::keypad::key_type key, bn::sprite_ptr& sprite) //controlla sprite_ptr&
 {
  bn::sprite_palette_ptr sprite_palette= sprite.palette(); //controlla
  if (bn::keypad::pressed(key))
  {  
     sprite_palette.set_fade(bn::colors::blue, 0.5);
  }
  else if (bn::keypad::held(key))
  {
    sprite_palette.set_fade(bn::colors::purple, 0.5);
  }
  else if (bn::keypad::released(key))
  {
    sprite_palette.set_fade(bn::colors::green, 0.5);
  }
  else
  {
    sprite_palette.set_fade_intensity(0); //condizione normale? Quando non succede nulla?
  }

}
 }

int main() 
{
   bn::core::init();
   bn::regular_bg_ptr background = bn::regular_bg_items::gba_sp.create_bg(0,-18);
   bn::regular_bg_ptr dialga = bn::regular_bg_items::dialga.create_bg(1000,1000);

   bn::sprite_ptr light = bn::sprite_items::light.create_sprite(1000,1000);
   bn::sprite_ptr up_sprite = bn::sprite_items::up_button.create_sprite(-33,2);
   bn::sprite_ptr down_sprite = bn::sprite_items::down_button.create_sprite(-33,18);
   bn::sprite_ptr left_sprite = bn::sprite_items::left_button.create_sprite(-41,10);
   bn::sprite_ptr right_sprite = bn::sprite_items::right_button.create_sprite(-25,10);
   bn::sprite_ptr a_sprite = bn::sprite_items::a_button.create_sprite(40,8);
   bn::sprite_ptr b_sprite = bn::sprite_items::b_button.create_sprite(18,15);
   bn::sprite_ptr start_sprite = bn::sprite_items::start_select_button.create_sprite(8,64);
   bn::sprite_ptr select_sprite = bn::sprite_items::select_button.create_sprite(-8,64);
   bn::sprite_ptr r_sprite = bn::sprite_items::r_button.create_sprite(60,-28);
/*
    bn::sprite_rotation_manager::set (bn::fixed(90),  left_sprite);
    bn::sprite_rotation_manager::set (bn::fixed(180), down_sprite);
    bn::sprite_rotation_manager::set (bn::fixed(270), right_sprite);   
*/
    bn::music_items::background.play(0.5); 
 

   while(true)
   {
     button_activation(bn::keypad::key_type::R, r_sprite);
     button_activation(bn::keypad::key_type::A, a_sprite);
     button_activation(bn::keypad::key_type::B, b_sprite);
     button_activation(bn::keypad::key_type::START, start_sprite);
     button_activation(bn::keypad::key_type::SELECT, select_sprite);
     button_activation(bn::keypad::key_type::UP, up_sprite);     
     button_activation(bn::keypad::key_type::DOWN, down_sprite);
     button_activation(bn::keypad::key_type::LEFT, left_sprite);
     button_activation(bn::keypad::key_type::RIGHT, right_sprite);


     if (bn::keypad::r_held() && bn::keypad::start_held() && bn::keypad::select_held())     
      {
         //bn::srite_ptr on = bn::sprite_items::turn_on.create_sprite(x,y);
         background = bn::regular_bg_items::gba_sp.create_bg(0,35);
         bn::sprite_visible_manager::set(false, select_sprite);
         bn::sprite_visible_manager::set(false, start_sprite);
         light = bn::sprite_items::light.create_sprite(53,40);
         r_sprite = bn::sprite_items::r_button.create_sprite(60,25);
         up_sprite = bn::sprite_items::up_button.create_sprite(-33,55);
         down_sprite = bn::sprite_items::down_button.create_sprite(-33,71);
         left_sprite = bn::sprite_items::left_button.create_sprite(-41,63);
         right_sprite = bn::sprite_items::right_button.create_sprite(-25,63);
         a_sprite = bn::sprite_items::a_button.create_sprite(40,61);
         b_sprite = bn::sprite_items::b_button.create_sprite(18,68);
         dialga = bn::regular_bg_items::dialga.create_bg(88,64);
         bn::music_items::dialga_theme.play(0.6);
      } 
     bn::core::update();
   }
 }

