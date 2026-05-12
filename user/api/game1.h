#ifndef GAME_H
#define GAME_H

#include "stm32f10x.h"
void LCD_DrawFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void Draw_Dinosaur(void);
void Erase_Dinosaur(void);
void Generate_Obstacle(void);
void Draw_Obstacle(void);
void Erase_Obstacle(void);
void Game_Update(void);
void Dinosaur_Game(void);
_Bool Check_Collision(void);


#endif
