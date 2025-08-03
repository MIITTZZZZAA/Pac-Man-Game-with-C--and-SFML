#pragma once

#define _CRT_SECURE_NO_DEPRECATE

#include <vector>
#include <ctime>
#include <sstream>
#include <iostream>
#include <fstream>
#include <math.h>
#include <stdlib.h >
#include"SFML/Audio.hpp"
#include"SFML/Graphics.hpp"
#include"SFML/Window.hpp"
#include"SFML/System.hpp"
#include <io.h> 
#include <string>
#include<stdio.h>



class Game
{
private:
	//variabile
	//window
	std::ofstream FisierScor;
	std::ifstream CitireFisier;
	sf::RenderWindow* window;
	sf::VideoMode videoMode;
	sf::Event ev;
	sf::Texture textura;
	sf::Texture textura1;
	sf::Texture textura_vieti;

	sf::Texture texturaasteroid0;
	sf::Texture texturaasteroid1;
	sf::Texture texturaasteroid2;
	sf::Texture texturaasteroid3;
	sf::Texture texturaasteroid4;
	sf::Texture texturaasteroid5;
	sf::Texture texturaasteroid6;
	sf::Texture texturaasteroid7;
	sf::Texture fundal;
	sf::Image poza;
	sf::Sprite sprite;
	sf::Sprite background;
	
	std::vector<std::vector<bool>> mask;
	//mouse positions
	sf::Vector2i mousePosWindow;
	sf::Vector2f mousePosView;

	//game logic
	FILE* fisier;


	unsigned points;
	
	int health;
	bool endGame;
	bool start_clasic;
	bool sfarsit_clasic;
	bool start_time;
	bool sfarsit_time;

	int nrvieti;
	bool sfarsit_joc_clasic;
	bool sfarsit_joc_time;
	int puncte;
	
	int highscore;
	int highscore1;
	
	//Resources
	sf::Font font_clasic;
	sf::Font font_time;
	//Text
	sf::Text start_clasicText;
	sf::Text TopScoreText;
	sf::Text ExitText;

	sf::Text start_timeText;
	

	sf::Text HighScoreText_clasic;

	sf::Music PewPew;
	sf::Music Coliziune;
	sf::Music AsteroidDistrus;
	sf::Music MuzicaFundaJoc;
	sf::Music GameOverSound;
	sf::Music ButonSunet;
	sf::Music HS;
	sf::Music MuzicaFunda;

	// game object
	

	std::vector<sf::Sprite> enemies;
	sf::Sprite enemy;
	sf::Sprite naveta;
	std::vector<sf::Sprite> vieti;
	sf::Sprite viata;
	sf::RectangleShape bullet;
	std::vector<float> Pozxbulletmouse;
	std::vector<float> Pozybulletmouse;
	std::vector<float> Pozxbullet;
	std::vector<float> Pozybullet;
	
	std::vector<float> Pozxmeteoritmouse;
	std::vector<float> Pozymeteoritmouse;
	std::vector<float> Pozxmeteoriti;
	std::vector<float> Pozymeteoriti;
	std::vector<float> rotire;
	std::vector<float> directirerotire;
	float randomrotire;
	float rotireinamic;
	bool is_file_exist(const std::string& Filename);

	int rotatie;
	float x_poz_pereti;
	float y_poz_pereti;
	float xmeteorit;
	float ymeteorit;
	int spawnrandom;

	float xnava;
	float ynava;
	float xbullet;
	float ybullet;
	
	int pozxviata;
	int pozyviata;
	
	
	std::vector<sf::RectangleShape> bullets;

	//private f
	void initWindow();
	void initVariable();
	void initFonts();
	void initText();


	sf::Sprite pac;
	sf::Sprite knight;

	sf::Sprite pac_aux;
	sf::Sprite knight_aux;
	float x_pac;
	float y_pac;
	std::vector<sf::Sprite> pereti_time;
	std::vector<sf::Sprite> pereti;
	sf::Sprite p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10,p11,p12,p13;
	sf::Texture t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10,t11,t12,t13;

	sf::Sprite a0, a1, a2, a3, a4, a5, a6, a7, a8, a9;
	sf::Texture b0, b1, b2, b3, b4, b5, b6, b7, b8, b9;

	std::vector<sf::Sprite> foods_clasic;
	sf::Sprite food;
	sf::Texture textura_food;

	
	sf::Sprite portal1_clasic;
	sf::Sprite portal2_clasic;
	sf::Texture textura_portal;

	bool aux; bool aux1;
	int aux_food_x;
	int aux_food_y;
	int aux_poz_food;

	std::vector<sf::Sprite> fantome;
	sf::Sprite fantoma;
	sf::Sprite fantoma_aux;
	std::vector<sf::Sprite> dragoni;
	sf::Sprite dragon;
	sf::Sprite dragon_aux;
	sf::Texture d1, d2, d3;


	sf::Sprite fan1, fan2, fan3, fan4;
	sf::Sprite fantoma_test;
	sf::Texture f1, f2, f3, f4, f5, f6, f7, f8;



	sf::Text Text_scor;
	sf::Text Text_start_clasic;
	sf::Text Text_scor_final_clasic;
	sf::Text Text_scor_final_time;
	sf::Text Text_menu_clasic;
	sf::Text Text_menu_time;
	sf::Text Text_GameOver_clasic;
	sf::Text Text_High_Score_Clasic;
	sf::Text Text_High_Score_Time;

	sf::Text Text_start_time;
	sf::Text Text_scor_time;



	sf::Music sunet_mancare_clasic;
	sf::Music sunet_portal_clasic;
	sf::Music sunet_coliziune_clasic;
	sf::Music sunet_mancat_tot_clasic;

	bool vector_miscare_verde[4];
	bool vector_miscare_rosu[4];
	bool vector_miscare_roz[4];
	bool vector_miscare_albastru[4];
	int valori_rand_verde[4];
	int valori_rand_rosu[4];
	int valori_rand_roz[4];
	int valori_rand_albastru[4];
	int k;

	int aux_miscare_verde, aux_miscare_roz, aux_miscare_rosu, aux_miscare_albastra;
	
	
	int mutare_pixeli_fantoma;
	int mutare_pixeli_dragon;
	int fantoma_coord_x;
	int fantoma_coord_y;
	int pixel;
	int w;

	int contor = 1;
	int viteza_fantome;
	int viteza_dragoni;

	int radius;
	bool urmarire;

	int poz_x_fantoma;
	int poz_y_fantoma;

	int poz_x_dragon;
	int poz_y_dragon;

	int poz_x_pac;
	int poz_y_pac;

	int poz_x_knight;
	int poz_y_knight;
	int timp;
	
public:
	
	Game();
	virtual ~Game();
	//accesors
	const bool running() const; 
	const bool getEndGame() const;

	//functii
	void update();
	void render();
	void pollEvents();
	void updateMousePosition();
	void renderText(sf::RenderTarget& target);
	void updateText();

	void rendervieti(sf::RenderTarget& target);

	void updateviata();
	void initviata();

	void resetGame();
	void UpdateTopScore();
	void getTopScore();

	void init_pereti();
	void init_pereti1();

	void render_pereti(sf::RenderTarget& target);
	void render_pereti1(sf::RenderTarget& target);

	void init_pac();
	void render_pac(sf::RenderTarget& target);
	void update_pac();

	void init_knight();
	void render_knight(sf::RenderTarget& target);
	void update_knight();

	void init_food();
	void render_food(sf::RenderTarget& target);
	void update_food();

	void init_fantome();
	void render_fantome(sf::RenderTarget& target);

	void update_rosu();
	void update_rosu_d();
	void update_roz();
	void update_verde();
	void update_verde_d();
	void update_albastra();

	void update_pozitie_fantoma_verde();
	void update_pozitie_fantoma_rosu();
	void update_pozitie_fantoma_roz();
	void update_pozitie_fantoma_albastra();
	void update_pozitie_dragon_rosu();
	void update_pozitie_dragon_verde();


	int timp_checkpoint();
	void get_positions(int q);
	void get_positions1(int q);

	void init_dragoni();
	void render_dragoni(sf::RenderTarget& target);

 };

	

