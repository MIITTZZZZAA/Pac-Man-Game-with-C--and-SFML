#include "Game.h"

#include<ctime>;

#ifdef __unix__
# include <unistd.h>
#elif defined _WIN32
# include <windows.h>
#define sleep(x) Sleep(1000 * (x))
#endif

# define M_PI           3.14159265358979323846 


#include <chrono>
using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;
using std::chrono::duration;
using std::chrono::milliseconds;


//private functions
void Game::initWindow()
{
	this->videoMode.height = 870;
	this->videoMode.width = 1280;
	this->window = new sf::RenderWindow(sf::VideoMode(this->videoMode), "Arcade", sf::Style::Titlebar | sf::Style::Close);
	this->window->setPosition(sf::Vector2i(0.f, 0.f));
	this->window->setFramerateLimit(144);
	//this->fundal.loadFromFile("Media/fundal.png");
	//this->sprite.setTexture(this->fundal);
	this->window->draw(this->sprite);
	this->MuzicaFunda.openFromFile("Sunete/fundal.wav");
	this->MuzicaFunda.setVolume(5.f);
	this->MuzicaFunda.play();
	this->MuzicaFunda.setLoop(true);
}
void Game::initVariable()
{
	this->window = nullptr;
	aux = false;
	this->puncte = 0;
	this->start_clasic = false;
	for (int i = 0; i < 4; i++) { this->vector_miscare_verde[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_rosu[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_roz[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_albastru[i] = false; }
	for (int i = 0; i < 4; i++) { this->valori_rand_verde[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_rosu[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_roz[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_albastru[i] = 0; }
	this->aux_miscare_verde = 1;
	this->mutare_pixeli_fantoma = 1;
	this->mutare_pixeli_dragon = 1;
	this->pixel = 2;
	this->viteza_fantome = 200;
	this->viteza_dragoni = 200;
	this->fantome.clear();
	this->urmarire = false;
	this->radius = 200;
}

//constructor destructor
Game::Game()
{
	this->initVariable();
	this->initWindow();
	this->initText();
	this->init_pereti();
	this->init_pereti1();
	this->init_pac();
	this->init_knight();
	this->init_food();
	this->initFonts();
	this->init_fantome();
	this->initviata();
	this->init_dragoni();

}

Game::~Game()
{
	delete this->window; 
}

const bool Game::running() const
{
	return this->window->isOpen();
}
const bool Game::getEndGame() const
{
	return this->endGame;
}

//funcionii primare
void Game::update()
{
	this->pollEvents();
	this->updateText();
	this->updateMousePosition();
	if (this->start_clasic)
	{
		this->update_pac();
		this->update_food();
		if (this->viteza_fantome > 3)
		{
			this->update_roz();
			this->update_verde();
		    this->update_rosu();
			
			this->update_albastra();
			this->viteza_fantome = 1;
		}
		this->viteza_fantome = viteza_fantome + 1;	
	}
	else if (this->start_time)
	{
		this->updateText();
		if (this->sfarsit_joc_time == false)
		{
			this->update_knight();
			if (this->viteza_dragoni > 3)
			{
				this->update_rosu_d();
				this->update_verde_d();

				this->viteza_dragoni = 1;
			}
			this->viteza_dragoni = viteza_dragoni + 1;
		}	
	}
	
}
void Game::render()
{
	this->window->clear();
	this->window->draw(this->sprite);
	this->renderText(*this->window);
	if (this->start_clasic)
	{
		this->render_pereti(*this->window);
		this->render_pac(*this->window);
		this->render_food(*this->window);
		this->render_fantome(*this->window);
		this->rendervieti(*this->window);
	}
	else if (this->start_time && this->sfarsit_joc_time == false)
	{
		this->render_pereti1(*this->window);
		this->render_knight(*this->window);
		this->render_dragoni(*this->window);
	}

	this->window->display(); 
}
void Game::pollEvents()
{
	while (this->window->pollEvent(this->ev))
	{
		switch (this->ev.type)
		{
		case sf::Event::Closed:
			this->window->close();
			break;
		case sf::Event::KeyPressed:
			if (this->ev.key.code == sf::Keyboard::Escape)
				this->window->close();
			break;
		}
	}
}

void Game::init_pereti()
{
	this->p0.setPosition(30, 0); this->t0.loadFromFile("Media/t0.png"); this->p0.setTexture(this->t0); this->pereti.push_back(this->p0);
	this->p0.setPosition(30, 840);  this->p0.setTexture(this->t0); this->pereti.push_back(this->p0);this->p0.setPosition(435 , 0);  this->p0.setTexture(this->t0); this->pereti.push_back(this->p0);this->p0.setPosition(435, 840);  this->p0.setTexture(this->t0); this->pereti.push_back(this->p0);
	
	this->p1.setPosition(0, 0); this->t1.loadFromFile("Media/t1.png"); this->p1.setTexture(this->t1); this->pereti.push_back(this->p1);
	this->p1.setPosition(0, 570); this->pereti.push_back(this->p1);this->p1.setPosition(840, 0); this->pereti.push_back(this->p1);this->p1.setPosition(840, 570); this->pereti.push_back(this->p1);
	
	this->p2.setPosition(0, 270); this->t2.loadFromFile("Media/t2.png"); this->p2.setTexture(this->t2); this->pereti.push_back(this->p2);this->p2.setPosition(0, 570); this->pereti.push_back(this->p2);this->p2.setPosition(690, 270);  this->pereti.push_back(this->p2);
	this->p2.setPosition(690, 570); this->pereti.push_back(this->p2);this->p2.setPosition(0, 390); this->p1.setTexture(this->t2); this->pereti.push_back(this->p2);
	this->p2.setPosition(0, 450); this->pereti.push_back(this->p2);this->p2.setPosition(690, 390); this->pereti.push_back(this->p2);this->p2.setPosition(690, 450); this->pereti.push_back(this->p2);
	
	this->p3.setPosition(150, 300); this->t3.loadFromFile("Media/t3.png"); this->p3.setTexture(this->t3); this->pereti.push_back(this->p3);
	this->p3.setPosition(150, 480);  this->pereti.push_back(this->p3);this->p3.setPosition(690, 300);  this->pereti.push_back(this->p3);this->p3.setPosition(690, 480);  this->pereti.push_back(this->p3);

	this->p4.setPosition(60, 60); this->t4.loadFromFile("Media/t4.png"); this->p4.setTexture(this->t4); this->pereti.push_back(this->p4);
	this->p4.setPosition(60, 120);  this->pereti.push_back(this->p4);this->p4.setPosition(60, 780);  this->pereti.push_back(this->p4);this->p4.setPosition(60, 720);  this->pereti.push_back(this->p4);this->p4.setPosition(690, 60);  this->pereti.push_back(this->p4);
	this->p4.setPosition(690, 120); this->pereti.push_back(this->p4);this->p4.setPosition(690, 780); this->pereti.push_back(this->p4);this->p4.setPosition(690, 720); this->pereti.push_back(this->p4);

	this->p5.setPosition(60, 180); this->t5.loadFromFile("Media/t5.png"); this->p5.setTexture(this->t5); this->pereti.push_back(this->p5);
	this->p5.setPosition(690, 180);  this->pereti.push_back(this->p5);this->p5.setPosition(690, 630);  this->pereti.push_back(this->p5);this->p5.setPosition(60, 630);  this->pereti.push_back(this->p5);

	this->p6.setPosition(210, 60); this->t6.loadFromFile("Media/t6.png"); this->p6.setTexture(this->t6); this->pereti.push_back(this->p6);
	this->p6.setPosition(210, 180);  this->pereti.push_back(this->p6);this->p6.setPosition(210, 330);  this->pereti.push_back(this->p6);this->p6.setPosition(210, 450);  this->pereti.push_back(this->p6);
	this->p6.setPosition(210, 600);  this->pereti.push_back(this->p6);this->p6.setPosition(210, 720);  this->pereti.push_back(this->p6);this->p6.setPosition(600, 60);  this->pereti.push_back(this->p6);
	this->p6.setPosition(600, 180);  this->pereti.push_back(this->p6);this->p6.setPosition(600, 330);  this->pereti.push_back(this->p6);this->p6.setPosition(600, 450);  this->pereti.push_back(this->p6);
	this->p6.setPosition(600, 600);  this->pereti.push_back(this->p6);this->p6.setPosition(600, 720);  this->pereti.push_back(this->p6);  this->p6.setPosition(510, 60);  this->pereti.push_back(this->p6);
	this->p6.setPosition(210, 180);  this->pereti.push_back(this->p6); this->p6.setPosition(210, 330);  this->pereti.push_back(this->p6); this->p6.setPosition(210, 450);  this->pereti.push_back(this->p6);
	this->p6.setPosition(300, 60);  this->pereti.push_back(this->p6);this->p6.setPosition(300, 720);  this->pereti.push_back(this->p6); this->p6.setPosition(510, 720);  this->pereti.push_back(this->p6);

	this->p7.setPosition(210, 270); this->t7.loadFromFile("Media/t7.png"); this->p7.setTexture(this->t7); this->pereti.push_back(this->p7);
	this->p7.setPosition(210, 540);  this->pereti.push_back(this->p7);this->p7.setPosition(510, 540);  this->pereti.push_back(this->p7);this->p7.setPosition(510, 270);  this->pereti.push_back(this->p7);

	this->p8.setPosition(300, 180); this->t8.loadFromFile("Media/t8.png"); this->p8.setTexture(this->t8); this->pereti.push_back(this->p8);
	this->p8.setPosition(300, 630);  this->pereti.push_back(this->p8);this->p8.setPosition(510, 630);  this->pereti.push_back(this->p8);this->p8.setPosition(510, 180);  this->pereti.push_back(this->p8);
	

	this->p9.setPosition(450, 120); this->t9.loadFromFile("Media/t9.png"); this->p9.setTexture(this->t9); this->pereti.push_back(this->p9);
	this->p9.setPosition(390, 120);  this->pereti.push_back(this->p9); this->p9.setPosition(390, 690);  this->pereti.push_back(this->p9); this->p9.setPosition(450, 690);  this->pereti.push_back(this->p9);

	this->p10.setPosition(300, 360); this->t10.loadFromFile("Media/t10.png"); this->p10.setTexture(this->t10); this->pereti.push_back(this->p10); this->p10.setPosition(480, 360);  this->pereti.push_back(this->p10);
	this->p10.setPosition(360, 360);  this->pereti.push_back(this->p10); this->p10.setPosition(420, 360);  this->pereti.push_back(this->p10); this->p10.setPosition(540, 360);  this->pereti.push_back(this->p10);
	this->p11.setPosition(300, 480); this->t11.loadFromFile("Media/t11.png"); this->p11.setTexture(this->t11); this->pereti.push_back(this->p11);
	this->p12.setPosition(390, 210); this->t12.loadFromFile("Media/t12.png"); this->p12.setTexture(this->t12); this->pereti.push_back(this->p12); this->p12.setPosition(390, 540);  this->pereti.push_back(this->p12);
	this->p13.setPosition(390, 30); this->t13.loadFromFile("Media/t13.png"); this->p13.setTexture(this->t13); this->pereti.push_back(this->p13);
	this->p13.setPosition(390, 780); this->pereti.push_back(this->p13);

	this->portal1_clasic.setPosition(0, 420); this->textura_portal.loadFromFile("Media/portal.png"); this->portal1_clasic.setTexture(this->textura_portal);
	this->portal2_clasic.setPosition(850, 420); this->textura_portal.loadFromFile("Media/portal.png"); this->portal2_clasic.setTexture(this->textura_portal);

}

void Game::init_food()
{
	float pozitie_food[1000][2] = { {40,40},{40,100},{130,160},{250,160},{340,160},{130,250},{40,160},{40,220},{100,40},{160,40},{220,40},{370,100},{310,40},{280,100},{130,100},{190,100},{280,220},{400,190},{370,220}, {190,220}, {190,340},{370,310},{100,430},{250,430},{490,40} };
	for (int i = 0; i < 25; i++)
	{
		this->food.setPosition(pozitie_food[i][0], pozitie_food[i][1]);
		this->textura_food.loadFromFile("Media/food.png");
		this->food.setTexture(this->textura_food);
		this->foods_clasic.push_back(this->food);

		this->food.setPosition(pozitie_food[i][0], 860 - pozitie_food[i][1]);
		this->textura_food.loadFromFile("Media/food.png");
		this->food.setTexture(this->textura_food);
		this->foods_clasic.push_back(this->food);

		this->food.setPosition(860 - pozitie_food[i][0], pozitie_food[i][1]);
		this->textura_food.loadFromFile("Media/food.png");
		this->food.setTexture(this->textura_food);
		this->foods_clasic.push_back(this->food);

		this->food.setPosition(860 - pozitie_food[i][0], 860 - pozitie_food[i][1]);
		this->textura_food.loadFromFile("Media/food.png");
		this->food.setTexture(this->textura_food);
		this->foods_clasic.push_back(this->food);
	}
}

void Game::init_pac()
{
	this->textura.loadFromFile("Media/dreapta.png");
	this->pac.setTexture(this->textura);
	this->pac.setPosition(60,30);
	this->pac_aux.setTexture(this->textura);
	this->pac_aux.setPosition(0,0);
	this->pac.setScale(sf::Vector2f(1.f, 1.f));
}

void Game::render_pereti(sf::RenderTarget& target)
{
	for (auto& e : this->pereti)
	{
		target.draw(e);
	}
	target.draw(this->portal1_clasic);
	target.draw(this->portal2_clasic);
}

void Game::render_food(sf::RenderTarget& target)
{
	for (auto& e : this->foods_clasic)
	{
		target.draw(e);
	}
}

void Game::render_pac(sf::RenderTarget& target)
{
	target.draw(this->pac);
}

void Game::update_pac()
{
	int i;
	this->aux = false;


	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) )
	{
		this->pac_aux.setPosition(this->pac.getPosition().x , this->pac.getPosition().y - 1);
		this->textura.loadFromFile("Media/sus.png");
		this->pac.setTexture(this->textura);
		for(int i=0;i<size(pereti);i++)
			if (this->pereti[i].getGlobalBounds().intersects(this->pac_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->pac.move(0, -1);
		}

	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		this->textura.loadFromFile("Media/jos.png");
		this->pac.setTexture(this->textura);
		this->pac_aux.setPosition(this->pac.getPosition().x, this->pac.getPosition().y + 1);
		for (int i = 0; i < size(pereti); i++)
			if (this->pereti[i].getGlobalBounds().intersects(this->pac_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->pac.move(0, 1);
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		this->textura.loadFromFile("Media/dreapta.png");
		this->pac.setTexture(this->textura);
		this->pac_aux.setPosition(this->pac.getPosition().x + 1, this->pac.getPosition().y);
		for (int i = 0; i < size(pereti); i++)
			if (this->pereti[i].getGlobalBounds().intersects(this->pac_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->pac.move(1, 0);
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		this->textura.loadFromFile("Media/stanga.png");
		this->pac.setTexture(this->textura);
		this->pac_aux.setPosition(this->pac.getPosition().x - 1, this->pac.getPosition().y);
		for (int i = 0; i < size(pereti); i++)
			if (this->pereti[i].getGlobalBounds().intersects(this->pac_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->pac.move(-1, 0);
		}
	}
	for (int i = 0; i < 4; i++)
	{
		if (this->portal1_clasic.getGlobalBounds().intersects(this->fantome[i].getGlobalBounds()))
		{
			this->fantome[i].setPosition(810, 420);
		}

		if (this->portal2_clasic.getGlobalBounds().intersects(this->fantome[i].getGlobalBounds()))
		{
			this->fantome[i].setPosition(60, 420);
		}
	}
	if (this->portal1_clasic.getGlobalBounds().intersects(this->pac.getGlobalBounds()))
	{
		this->pac.setPosition(830, 424);
		this->sunet_portal_clasic.openFromFile("Sunete/portal.wav");
		this->sunet_portal_clasic.setVolume(10.f);
		this->sunet_portal_clasic.play();
	}
		
	if (this->portal2_clasic.getGlobalBounds().intersects(this->pac.getGlobalBounds()))
	{
		this->pac.setPosition(40, 424);
		this->sunet_portal_clasic.openFromFile("Sunete/portal.wav");
		this->sunet_portal_clasic.setVolume(10.f);
		this->sunet_portal_clasic.play();
	}
	
	for (int i=0;i<4;i++)
		if (this->pac.getGlobalBounds().intersects(this->fantome[i].getGlobalBounds()))
		{
			this->sunet_coliziune_clasic.openFromFile("Sunete/coliziune_fantoma.wav");
			this->sunet_coliziune_clasic.setVolume(10.f);
			this->sunet_coliziune_clasic.play();
			sleep(1);
			this->updateviata();
			this->fantome.clear();
			this->init_fantome();
			this->init_pac();
		}


}

void Game::update_food()
{
	for (int i = 0; i < size(foods_clasic); i++)
	{
		if (this->foods_clasic[i].getGlobalBounds().intersects(this->pac.getGlobalBounds()))
		{
			this->puncte = puncte + 1;
			this->foods_clasic.erase(this->foods_clasic.begin() + i);
			this->sunet_mancare_clasic.openFromFile("Sunete/mancat.wav");
			this->sunet_mancare_clasic.setVolume(10.f);
			this->sunet_mancare_clasic.play();
			
		}

	}
	if (foods_clasic.empty())
	{
		this->init_food();
		this->sunet_mancat_tot_clasic.openFromFile("Sunete/mancat_tot.wav");
		this->sunet_mancat_tot_clasic.setVolume(10.f);
		this->sunet_mancat_tot_clasic.play();
	}
}

void Game::initFonts()
{
	this->font_clasic.loadFromFile("Fonts/font_pac.ttf");
	this->font_time.loadFromFile("Fonts/font_time.ttf");
	this->puncte = 0;
}

void Game::initText()
{
	this->Text_scor.setPosition(925, 100);this->Text_scor.setFont(this->font_clasic);this->Text_scor.setCharacterSize(60);this->Text_scor.setFillColor(sf::Color::Yellow);this->Text_scor.setString("None");
	this->Text_start_clasic.setPosition(500, 200); this->Text_start_clasic.setFont(this->font_clasic); this->Text_start_clasic.setCharacterSize(80); this->Text_start_clasic.setFillColor(sf::Color::Yellow); this->Text_start_clasic.setString("Clasic");
	this->Text_GameOver_clasic.setPosition(400, 200); this->Text_GameOver_clasic.setFont(this->font_clasic); this->Text_GameOver_clasic.setCharacterSize(80); this->Text_GameOver_clasic.setFillColor(sf::Color::Red); this->Text_GameOver_clasic.setString("None");
	this->Text_scor_final_clasic.setPosition(420, 300); this->Text_scor_final_clasic.setFont(this->font_clasic); this->Text_scor_final_clasic.setCharacterSize(80); this->Text_scor_final_clasic.setFillColor(sf::Color::Red); this->Text_scor_final_clasic.setString("None");
	this->Text_menu_clasic.setPosition(510, 600); this->Text_menu_clasic.setFont(this->font_clasic); this->Text_menu_clasic.setCharacterSize(80); this->Text_menu_clasic.setFillColor(sf::Color::Yellow); this->Text_menu_clasic.setString("None");

	this->Text_High_Score_Clasic.setPosition(10, 750); this->Text_High_Score_Clasic.setFont(this->font_clasic); this->Text_High_Score_Clasic.setCharacterSize(40); this->Text_High_Score_Clasic.setFillColor(sf::Color::Yellow); this->Text_High_Score_Clasic.setString("None");
	this->Text_High_Score_Time.setPosition(960, 740); this->Text_High_Score_Time.setFont(this->font_time); this->Text_High_Score_Time.setCharacterSize(50); this->Text_High_Score_Time.setFillColor(sf::Color::Red); this->Text_High_Score_Time.setString("None");

	this->Text_start_time.setPosition(490, 400); this->Text_start_time.setFont(this->font_time); this->Text_start_time.setCharacterSize(80); this->Text_start_time.setFillColor(sf::Color::Red); this->Text_start_time.setString("time mode");
	this->Text_scor_time.setPosition(490, 150); this->Text_scor_time.setFont(this->font_time); this->Text_scor_time.setCharacterSize(80); this->Text_scor_time.setFillColor(sf::Color::Red); this->Text_scor_time.setString("None");
	this->Text_menu_time.setPosition(530, 350); this->Text_menu_time.setFont(this->font_time); this->Text_menu_time.setCharacterSize(80); this->Text_menu_time.setFillColor(sf::Color::Red); this->Text_menu_time.setString("None");

	this->getTopScore();

	std::stringstream ss;
	ss << "Clasic highscore  \n                   " << highscore;
	this->Text_High_Score_Clasic.setString(ss.str());
	ss.str(std::string());

	std::stringstream ss1;
	ss1 << "time highscore  \n            " << highscore1;
	this->Text_High_Score_Time.setString(ss1.str());
	ss1.str(std::string());

}

void::Game::updateText()
{
	std::stringstream ss;

	if (this->start_clasic)
	{
		ss << "Score:  " << puncte;
		this->Text_scor.setString(ss.str());
		ss.str(std::string());
	}
	if (this->start_time)
	{
		ss << "Score:  " << puncte;
		this->Text_scor_time.setString(ss.str());
		ss.str(std::string());
	}
	if (this->Text_start_clasic.getGlobalBounds().contains(this->mousePosView) && sf::Mouse::isButtonPressed(sf::Mouse::Left))
	{
		this->start_clasic = true;
		this->sunet_portal_clasic.openFromFile("Sunete/buton_clasic.wav");
		this->sunet_portal_clasic.setVolume(10.f);
		this->sunet_portal_clasic.play();
		this->MuzicaFunda.openFromFile("Sunete/continuu.wav");
		this->MuzicaFunda.setVolume(7.f);
		this->MuzicaFunda.play();
		this->MuzicaFunda.setLoop(true);
	}
	if (this->Text_start_time.getGlobalBounds().contains(this->mousePosView) && sf::Mouse::isButtonPressed(sf::Mouse::Left))
	{
		this->start_time = true;
		this->timp = timp_checkpoint();
		this->MuzicaFunda.openFromFile("Sunete/fundal_time.wav");
		this->MuzicaFunda.setVolume(7.f);
		this->MuzicaFunda.play();
		this->MuzicaFunda.setLoop(true);
	}


	if (this->sfarsit_joc_clasic)
	{
		ss << "Game Over ";
		this->Text_GameOver_clasic.setString(ss.str());
		ss.str(std::string());

		ss << "Score: " << puncte;;
		this->Text_scor_final_clasic.setString(ss.str());
		ss.str(std::string());

		ss << "Back ";
		this->Text_menu_clasic.setString(ss.str());
		ss.str(std::string());
	}

	if (this->sfarsit_joc_time)
	{

		ss << "Back ";
		this->Text_menu_time.setString(ss.str());
		ss.str(std::string());
	}
	if (this->Text_menu_clasic.getGlobalBounds().contains(this->mousePosView) && sf::Mouse::isButtonPressed(sf::Mouse::Left) || this->Text_menu_time.getGlobalBounds().contains(this->mousePosView) && sf::Mouse::isButtonPressed(sf::Mouse::Left))
	{
		sleep(0.5);
		this->resetGame();
	}
}

void Game::renderText(sf::RenderTarget& target)
{
	if (this->start_clasic == false && this->sfarsit_joc_clasic == false && this->start_time == false && this->sfarsit_joc_time == false)
	{
		target.draw(this->Text_start_clasic);
		target.draw(this->Text_start_time);
		target.draw(this->Text_High_Score_Clasic);
		target.draw(this->Text_High_Score_Time);
	}
	else	
	if (this->start_clasic)
		target.draw(this->Text_scor);
	else
	if (this->start_time && this->sfarsit_joc_time == false)
		target.draw(this->Text_scor_time);
	else if (this->start_time && this->sfarsit_joc_time == true)
	{
		target.draw(this->Text_scor_time);
		target.draw(this->Text_menu_time);
	}
	else
	if (this->sfarsit_joc_clasic)
	{
		target.draw(this->Text_GameOver_clasic);
		target.draw(this->Text_scor_final_clasic);
		target.draw(this->Text_menu_clasic);
	}
	
}

void Game::init_fantome()
{
	this->f1.loadFromFile("Media/fantoma_rosie.png"); this->fantoma.setTexture(this->f1); this->fantoma.setPosition(510, 450); this->fantome.push_back(fantoma);
	this->f2.loadFromFile("Media/fantoma_roz.png"); this->fantoma.setTexture(this->f2); this->fantoma.setPosition(390, 450); this->fantome.push_back(fantoma);
	this->f3.loadFromFile("Media/fantoma_verde.png"); this->fantoma_test.setTexture(this->f3); this->fantoma_test.setPosition(450, 450); this->fantome.push_back(fantoma_test);
	this->f4.loadFromFile("Media/fantoma_albastra.png"); this->fantoma.setTexture(this->f4); this->fantoma.setPosition(330, 450); this->fantome.push_back(fantoma);
	this->f5.loadFromFile("Media/fantoma_rosie.png"); this->fantoma_aux.setTexture(this->f5); this->fantoma_aux.setPosition(450.5, 450.5);
	for (int i = 0; i < 4; i++) vector_miscare_verde[i] = false;
	for (int i = 0; i < 4; i++) vector_miscare_rosu[i] = false;
	for (int i = 0; i < 4; i++) vector_miscare_albastru[i] = false;
	for (int i = 0; i < 4; i++) vector_miscare_roz[i] = false;
	vector_miscare_verde[1] = true;
	vector_miscare_rosu[1] = true;
	vector_miscare_albastru[1] = true;
	vector_miscare_roz[1] = true;
}

void Game::render_fantome(sf::RenderTarget& target)
{
	for (auto& e : this->fantome)
	{
		target.draw(e);
	}
}

void Game::updateMousePosition()
{
	this->mousePosWindow = sf::Mouse::getPosition(*this->window);
	this->mousePosView = this->window->mapPixelToCoords(this->mousePosWindow);
}

void Game::update_pozitie_fantoma_verde()
{
	this->fantoma_aux.setPosition(this->fantome[2].getPosition().x, this->fantome[2].getPosition().y);


	this->aux = false;
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[0] = true;
	}
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[1] = true;
	}
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[2] = true;
	}
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);



	this->aux = false;
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[3] = true;
	}
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);

}
void Game::update_verde()
{
	this->contor = 0;
	this->update_pozitie_fantoma_verde();

	srand((int)time(0));

	for (int i = 0; i < 4; i++)
		if (vector_miscare_verde[i] == true) { this->valori_rand_verde[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_verde[i] = -1;

	if (aux_miscare_verde == 0) this->valori_rand_verde[1] = -1;
	else if (aux_miscare_verde == 1) this->valori_rand_verde[0] = -1;
	else if (aux_miscare_verde == 2) this->valori_rand_verde[3] = -1;
	else this->valori_rand_verde[2] = -1;

	this->get_positions(2);


	if ((vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == false) ||
		(vector_miscare_verde[0] == false && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true))
	{
		this->k = aux_miscare_verde;
	}
	else
		if (urmarire == true)
		{
			if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_fantoma < poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 0;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_fantoma >= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 0;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac > poz_x_fantoma) this->k = 1;
			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac <= poz_x_fantoma) this->k = 3;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 1;
			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

			

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_y_fantoma > poz_y_pac- 0) this->k = 1;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_y_fantoma < poz_y_pac+ 0) this->k = 0;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_pac - 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_pac + 0 < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_fantoma > poz_y_pac - 0) this->k = 1;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_fantoma < poz_y_pac + 0) this->k = 0;

			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_roz[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;

			else goto green;
		}

	else
	{
	green:

		switch (contor)
		{
		case 1:
			if (vector_miscare_verde[0] == true) this->k = 0;
			else if (vector_miscare_verde[1] == true) this->k = 1;
			else if (vector_miscare_verde[2] == true) this->k = 2;
			else this->k = 3;
			break;
		case 2:
			if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == false)
			{
				if (aux_miscare_verde == 0) { this->k = 0; }
				else if (aux_miscare_verde == 1) { this->k = 1; }
			}
			if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true)
			{
				if (aux_miscare_verde == 2) { this->k = 2; }
				else if (aux_miscare_verde == 3) { this->k = 3; }
			}
			else
			{
				if (aux_miscare_verde == 0) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_verde[i] == true && i != 1)
						{
							this->k = i; break;
						}
					}
				}
				else if (aux_miscare_verde == 1) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_verde[i] == true && i != 0)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_verde == 2) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_verde[i] == true && i != 3)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_verde == 3) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_verde[i] == true && i != 2)
						{
							this->k = i; break;
						}
					}
				}

			}
			break;

		case 3:
			if (aux_miscare_verde == 0)
			{
				this->k = rand() % 4;
				while (k == 1 || vector_miscare_verde[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_verde == 1)
			{
				this->k = rand() % 4;
				while (k == 0 || vector_miscare_verde[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_verde == 2)
			{
				this->k = rand() % 4;
				while (k == 3 || vector_miscare_verde[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_verde == 3)
			{
				this->k = rand() % 4;
				while (k == 2 || vector_miscare_verde[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			break;
		case 4: this->k = rand() % 4;
			break;

		default:break;

		}
	}

	
	
	this->aux_miscare_verde = k;
	this->urmarire = false;
	if (k == 0)
		this->fantome[2].move(0, pixel);
	else if (k == 1)
		this->fantome[2].move(0, -pixel);
	else if (k == 2)
		this->fantome[2].move(pixel, 0);
	else if (k == 3)
		this->fantome[2].move(-pixel, 0);

}


void Game::update_pozitie_fantoma_rosu()
{
	this->fantoma_aux.setPosition(this->fantome[0].getPosition().x, this->fantome[0].getPosition().y);


	this->aux = false;
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[0] = true;
	}
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[1] = true;
	}
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[2] = true;
	}
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);



	this->aux = false;
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[3] = true;
	}
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);

}
void Game::update_rosu()
{
	this->contor = 0;
	this->update_pozitie_fantoma_rosu();

	

	for (int i = 0; i < 4; i++)
		if (vector_miscare_rosu[i] == true) { this->valori_rand_rosu[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_rosu[i] = -1;

	if (aux_miscare_rosu == 0) this->valori_rand_rosu[1] = -1;
	else if (aux_miscare_rosu == 1) this->valori_rand_rosu[0] = -1;
	else if (aux_miscare_rosu == 2) this->valori_rand_rosu[3] = -1;
	else this->valori_rand_rosu[2] = -1;

	this->get_positions(0);

	if ((vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == false) ||
		(vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true))
	{
		this->k = aux_miscare_rosu;
	}
	else
		if (urmarire == true)
		{
			if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_fantoma < poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 0;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_fantoma >= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 0;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac > poz_x_fantoma) this->k = 1;
			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac <= poz_x_fantoma) this->k = 3;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 1;
			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_y_fantoma > poz_y_pac- 0) this->k = 1;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_y_fantoma < poz_y_pac+ 0) this->k = 0;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;



			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_pac - 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_pac + 0 < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_fantoma > poz_y_pac - 0) this->k = 1;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_fantoma < poz_y_pac + 0) this->k = 0;


			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_roz[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;

			else goto red;
		}
	
	else
	{ 
		red:
	switch (contor)
	{
	case 1:
		if (vector_miscare_rosu[0] == true) this->k = 0;
		else if (vector_miscare_rosu[1] == true) this->k = 1;
		else if (vector_miscare_rosu[2] == true) this->k = 2;
		else this->k = 3;
		break;
	case 2:
		if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == false)
		{
			if (aux_miscare_rosu == 0) { this->k = 0; }
			else if (aux_miscare_rosu == 1) { this->k = 1; }
		}
		if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true)
		{
			if (aux_miscare_rosu == 2) { this->k = 2; }
			else if (aux_miscare_rosu == 3) { this->k = 3; }
		}
		else
		{
			if (aux_miscare_rosu == 0) {
				for (int i = 0; i < 4; i++) {
					if (vector_miscare_rosu[i] == true && i != 1)
					{
						this->k = i; break;
					}
				}
			}
			else if (aux_miscare_rosu == 1) {
				for (int i = 0; i < 4; i++) {
					if (vector_miscare_rosu[i] == true && i != 0)
					{
						this->k = i; break;
					}
				}
			} if (aux_miscare_rosu == 2) {
				for (int i = 0; i < 4; i++) {
					if (vector_miscare_rosu[i] == true && i != 3)
					{
						this->k = i; break;
					}
				}
			} if (aux_miscare_rosu == 3) {
				for (int i = 0; i < 4; i++) {
					if (vector_miscare_rosu[i] == true && i != 2)
					{
						this->k = i; break;
					}
				}
			}

		}
		break;

	case 3:
		if (aux_miscare_rosu == 0)
		{
			this->k = rand() % 4;
			while (k == 1 || vector_miscare_rosu[k] == false)
			{
				this->k = rand() % 4;
			}
		}
		if (aux_miscare_rosu == 1)
		{
			this->k = rand() % 4;
			while (k == 0 || vector_miscare_rosu[k] == false)
			{
				this->k = rand() % 4;
			}
		}
		if (aux_miscare_rosu == 2)
		{
			this->k = rand() % 4;
			while (k == 3 || vector_miscare_rosu[k] == false)
			{
				this->k = rand() % 4;
			}
		}
		if (aux_miscare_rosu == 3)
		{
			this->k = rand() % 4;
			while (k == 2 || vector_miscare_rosu[k] == false)
			{
				this->k = rand() % 4;
			}
		}
		break;
	case 4: this->k = rand() % 4;
		break;
	default:break;


	}
	}



	this->aux_miscare_rosu = k;
	this->urmarire = false;

	if (k == 0)
		this->fantome[0].move(0, pixel);
	else if (k == 1)
		this->fantome[0].move(0, -pixel);
	else if (k == 2)
		this->fantome[0].move(pixel, 0);
	else if (k == 3)
		this->fantome[0].move(-pixel, 0);


}

void Game::update_pozitie_fantoma_roz()
{
	this->fantoma_aux.setPosition(this->fantome[1].getPosition().x, this->fantome[1].getPosition().y);


	this->aux = false;
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_roz[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_roz[0] = true;
	}
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_roz[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_roz[1] = true;
	}
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_roz[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_roz[2] = true;
	}
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);



	this->aux = false;
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_roz[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_roz[3] = true;
	}
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);

}
void Game::update_roz()
{
	this->contor = 0;
	this->update_pozitie_fantoma_roz();
	

	for (int i = 0; i < 4; i++)
		if (vector_miscare_roz[i] == true) { this->valori_rand_roz[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_roz[i] = -1;

	if (aux_miscare_roz == 0) this->valori_rand_roz[1] = -1;
	else if (aux_miscare_roz == 1) this->valori_rand_roz[0] = -1;
	else if (aux_miscare_roz == 2) this->valori_rand_roz[3] = -1;
	else this->valori_rand_roz[2] = -1;
	
	this->get_positions(1);


	if ((vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == false) ||
		(vector_miscare_roz[0] == false && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true))
	{
		this->k = aux_miscare_roz;
	}
	else
		if (urmarire == true)
		{
			if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_y_fantoma < poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 0;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_y_fantoma >= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 0;

			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac > poz_x_fantoma) this->k = 1;
			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac <= poz_x_fantoma) this->k = 3;

			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 1;
			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;


			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_y_fantoma > poz_y_pac- 0) this->k = 1;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_y_fantoma < poz_y_pac+ 0) this->k = 0;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;

			else if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_x_pac - 0 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_x_pac + 0 < poz_x_fantoma) this->k = 3;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == false && poz_y_fantoma > poz_y_pac - 0) this->k = 1;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == true && poz_y_fantoma < poz_y_pac + 0) this->k = 0;




			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_x_pac- 30 > poz_x_fantoma) this->k = 2;
			else if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true && poz_x_pac+ 30 < poz_x_fantoma) this->k = 3;

			else goto pink;
		}
	else
	{
	pink:

		switch (contor)
		{
		case 1:
			if (vector_miscare_roz[0] == true) this->k = 0;
			else if (vector_miscare_roz[1] == true) this->k = 1;
			else if (vector_miscare_roz[2] == true) this->k = 2;
			else this->k = 3;
			break;
		case 2:
			if (vector_miscare_roz[0] == true && vector_miscare_roz[1] == true && vector_miscare_roz[2] == false && vector_miscare_roz[3] == false)
			{
				if (aux_miscare_roz == 0) { this->k = 0; }
				else if (aux_miscare_roz == 1) { this->k = 1; }
			}
			if (vector_miscare_roz[0] == false && vector_miscare_roz[1] == false && vector_miscare_roz[2] == true && vector_miscare_roz[3] == true)
			{
				if (aux_miscare_roz == 2) { this->k = 2; }
				else if (aux_miscare_roz == 3) { this->k = 3; }
			}
			else
			{
				if (aux_miscare_roz == 0) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_roz[i] == true && i != 1)
						{
							this->k = i; break;
						}
					}
				}
				else if (aux_miscare_roz == 1) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_roz[i] == true && i != 0)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_roz == 2) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_roz[i] == true && i != 3)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_roz == 3) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_roz[i] == true && i != 2)
						{
							this->k = i; break;
						}
					}
				}

			}
			break;

		case 3:
			if (aux_miscare_roz == 0)
			{
				this->k = rand() % 4;
				while (k == 1 || vector_miscare_roz[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_roz == 1)
			{
				this->k = rand() % 4;
				while (k == 0 || vector_miscare_roz[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_roz == 2)
			{
				this->k = rand() % 4;
				while (k == 3 || vector_miscare_roz[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_roz == 3)
			{
				this->k = rand() % 4;
				while (k == 2 || vector_miscare_roz[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			break;
		case 4: this->k = rand() % 4;
			break;
		default:break;

		}
	}



	this->aux_miscare_roz = k;
	this->urmarire = false;
	if (k == 0)
		this->fantome[1].move(0, pixel);
	else if (k == 1)
		this->fantome[1].move(0, -pixel);
	else if (k == 2)
		this->fantome[1].move(pixel, 0);
	else if (k == 3)
		this->fantome[1].move(-pixel, 0);


}

void Game::update_pozitie_fantoma_albastra()
{
	this->fantoma_aux.setPosition(this->fantome[3].getPosition().x, this->fantome[3].getPosition().y);


	this->aux = false;
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_albastru[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_albastru[0] = true;
	}
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(0, -mutare_pixeli_fantoma);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_albastru[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_albastru[1] = true;
	}
	this->fantoma_aux.move(0, mutare_pixeli_fantoma);

	this->aux = false;
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_albastru[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_albastru[2] = true;
	}
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);



	this->aux = false;
	this->fantoma_aux.move(-mutare_pixeli_fantoma, 0);
	for (int i = 0; i < size(pereti); i++)
		if (pereti[i].getGlobalBounds().intersects(fantoma_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_albastru[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_albastru[3] = true;
	}
	this->fantoma_aux.move(mutare_pixeli_fantoma, 0);

}
void Game::update_albastra()
{
	this->contor = 0;
	this->update_pozitie_fantoma_albastra();

	
	for (int i = 0; i < 4; i++)
		if (vector_miscare_albastru[i] == true) { this->valori_rand_albastru[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_albastru[i] = -1;

	if (aux_miscare_albastra == 0) this->valori_rand_albastru[1] = -1;
	else if (aux_miscare_albastra == 1) this->valori_rand_albastru[0] = -1;
	else if (aux_miscare_albastra == 2) this->valori_rand_albastru[3] = -1;
	else this->valori_rand_albastru[2] = -1;

	this->get_positions(3);


	if ((vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == false) ||
		(vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true))
	{
		this->k = aux_miscare_albastra;
	}
	else
	if (urmarire == true)
	{
		if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_y_fantoma < poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 0;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_y_fantoma >= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;

		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 3;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 0;

		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_y_fantoma > poz_y_pac && poz_x_pac > poz_x_fantoma) this->k = 1;
		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_y_fantoma <= poz_y_pac && poz_x_pac <= poz_x_fantoma) this->k = 3;

		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_y_fantoma > poz_y_pac && poz_x_pac < poz_x_fantoma) this->k = 1;
		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_y_fantoma <= poz_y_pac && poz_x_pac >= poz_x_fantoma) this->k = 2;


		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_y_fantoma > poz_y_pac - 0) this->k = 1;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_y_fantoma < poz_y_pac + 0) this->k = 0;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_x_pac - 30 > poz_x_fantoma) this->k = 2;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_x_pac + 30 < poz_x_fantoma) this->k = 3;


		else if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == false && poz_y_fantoma > poz_y_pac- 0) this->k = 1;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == true && poz_y_fantoma < poz_y_pac+ 0) this->k = 0;

		
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_x_pac- 0 > poz_x_fantoma) this->k = 2;
		else if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true && poz_x_pac+ 0 < poz_x_fantoma) this->k = 3;

		else goto blue;
	}
	else
	{
	blue:

		switch (contor)
		{
		case 1:
			if (vector_miscare_albastru[0] == true) this->k = 0;
			else if (vector_miscare_albastru[1] == true) this->k = 1;
			else if (vector_miscare_albastru[2] == true) this->k = 2;
			else this->k = 3;
			break;
		case 2:
			if (vector_miscare_albastru[0] == true && vector_miscare_albastru[1] == true && vector_miscare_albastru[2] == false && vector_miscare_albastru[3] == false)
			{
				if (aux_miscare_albastra == 0) { this->k = 0; }
				else if (aux_miscare_albastra == 1) { this->k = 1; }
			}
			if (vector_miscare_albastru[0] == false && vector_miscare_albastru[1] == false && vector_miscare_albastru[2] == true && vector_miscare_albastru[3] == true)
			{
				if (aux_miscare_albastra == 2) { this->k = 2; }
				else if (aux_miscare_albastra == 3) { this->k = 3; }
			}
			else
			{
				if (aux_miscare_albastra == 0) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_albastru[i] == true && i != 1)
						{
							this->k = i; break;
						}
					}
				}
				else if (aux_miscare_albastra == 1) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_albastru[i] == true && i != 0)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_albastra == 2) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_albastru[i] == true && i != 3)
						{
							this->k = i; break;
						}
					}
				} if (aux_miscare_albastra == 3) {
					for (int i = 0; i < 4; i++) {
						if (vector_miscare_albastru[i] == true && i != 2)
						{
							this->k = i; break;
						}
					}
				}

			}
			break;

		case 3:
			if (aux_miscare_albastra == 0)
			{
				this->k = rand() % 4;
				while (k == 1 || vector_miscare_albastru[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_albastra == 1)
			{
				this->k = rand() % 4;
				while (k == 0 || vector_miscare_albastru[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_albastra == 2)
			{
				this->k = rand() % 4;
				while (k == 3 || vector_miscare_albastru[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			if (aux_miscare_albastra == 3)
			{
				this->k = rand() % 4;
				while (k == 2 || vector_miscare_albastru[k] == false)
				{
					this->k = rand() % 4;
				}
			}
			break;
		case 4: this->k = rand() % 4;
			break;
		default:break;


		}
	}



	this->aux_miscare_albastra = k;
	this->urmarire = false;
	if (k == 0)
		this->fantome[3].move(0, pixel);
	else if (k == 1)
		this->fantome[3].move(0, -pixel);
	else if (k == 2)
		this->fantome[3].move(pixel, 0);
	else if (k == 3)
		this->fantome[3].move(-pixel, 0);


}


void Game::initviata()
{
	this->pozxviata = 1000;
	this->pozyviata = 250;
	this->nrvieti = 5;

	for (int i = 0; i < this->nrvieti; i++)
	{
		this->textura_vieti.loadFromFile("Media/viata3.png");
		this->viata.setTexture(this->textura_vieti);
		this->viata.setPosition(this->pozxviata, this->pozyviata);
		this->viata.setScale(sf::Vector2f(1.f, 1.f));
		this->pozyviata = pozyviata + viata.getTexture()->getSize().y + 10;
		this->vieti.push_back(this->viata);
	}
}
void Game::updateviata()
{
	if (nrvieti > 1)
	{
		this->vieti.pop_back();
		this->nrvieti = nrvieti - 1;
	}
	else
	{
		this->start_clasic = false;
		this->sfarsit_joc_clasic = true;
		this->UpdateTopScore();
		this->GameOverSound.openFromFile("Sunete/GameOver.wav");
		this->GameOverSound.play();
	}
}
void Game::rendervieti(sf::RenderTarget& target)
{
	for (auto& e : this->vieti)
	{
		target.draw(e);
	}
}

void Game::UpdateTopScore()
{
	if (this->start_clasic)
	{
		std::ifstream readFile;
		readFile.open("Score_clasic.txt");
		if (readFile.is_open())
		{
			while (!readFile.eof())
			{
				readFile >> highscore;
			}
		}
		readFile.close();

		std::ofstream writeFile("Score_clasic.txt");
		if (writeFile.is_open())
		{
			if (puncte > highscore)
			{
				highscore = puncte;
			}
			writeFile << highscore;
		}
	}
	if (this->start_time)
	{
		std::ifstream readFile;
		readFile.open("Score_time.txt");
		if (readFile.is_open())
		{
			while (!readFile.eof())
			{
				readFile >> highscore1;
			}
		}
		readFile.close();

		std::ofstream writeFile("Score_time.txt");
		if (writeFile.is_open())
		{
			if (puncte > highscore1)
			{
				highscore1 = puncte;
			}
			writeFile << highscore1;
		}
	}

}
void Game::getTopScore()
{
	std::ifstream readFile;
	readFile.open("Score_clasic.txt");
	if (readFile.is_open())
	{
		while (!readFile.eof())
		{
			readFile >> highscore;
		}
	}
	readFile.close();



	std::ifstream readFile1;
	readFile.open("Score_time.txt");
	if (readFile.is_open())
	{
		while (!readFile.eof())
		{
			readFile >> highscore1;
		}
	}
	readFile1.close();


}

void Game::get_positions(int q)
{
	this->poz_x_pac = this->pac.getPosition().x;
	this->poz_y_pac = this->pac.getPosition().y;
	this->poz_x_fantoma = this->fantome[q].getPosition().x;
	this->poz_y_fantoma = this->fantome[q].getPosition().y;
	if (abs(poz_x_pac - poz_x_fantoma) < radius && abs(poz_y_pac - poz_y_fantoma) < radius)
		this->urmarire = true;
	else
		this->urmarire = false;
}
void Game::get_positions1(int q)
{
	this->poz_x_knight = this->knight.getPosition().x;
	this->poz_y_knight = this->knight.getPosition().y;
	this->poz_x_dragon = this->dragoni[q].getPosition().x;
	this->poz_y_dragon = this->dragoni[q].getPosition().y;
	if (abs(poz_x_knight - poz_x_dragon) < radius && abs(poz_y_knight - poz_y_dragon) < radius)
		this->urmarire = true;
	else
		this->urmarire = false;
}

void Game::resetGame()
{
	this->fantome.clear();
	this->foods_clasic.clear();
	this->dragoni.clear();

	this->init_pac();
	this->init_food();
	this->init_fantome();
	this->initText();
	this->initviata();

	this->MuzicaFunda.stop();
	this->MuzicaFunda.openFromFile("Sunete/fundal.wav");
	this->MuzicaFunda.setVolume(5.f);
	this->MuzicaFunda.play();
	this->MuzicaFunda.setLoop(true);

	this->init_knight();
	this->init_dragoni();

	aux = false;
	this->puncte = 0;
	
	for (int i = 0; i < 4; i++) { this->vector_miscare_verde[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_rosu[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_roz[i] = false; }
	for (int i = 0; i < 4; i++) { this->vector_miscare_albastru[i] = false; }
	for (int i = 0; i < 4; i++) { this->valori_rand_verde[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_rosu[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_roz[i] = 0; }
	for (int i = 0; i < 4; i++) { this->valori_rand_albastru[i] = 0; }

	this->aux_miscare_verde = 1;
	this->aux_miscare_albastra = 1;
	this->aux_miscare_rosu = 1;
	this->aux_miscare_roz = 1;

	this->viteza_fantome = 100;
	this->viteza_dragoni = 100;
	

	this->sfarsit_joc_clasic = false;
	this->start_clasic = false;
	this->sfarsit_joc_time = false;
	this->start_time = false;

}










void Game::init_pereti1()
{
	this->a0.setPosition(300, 300); this->b0.loadFromFile("Media/perete_stanga.png"); this->a0.setTexture(this->b0); this->pereti_time.push_back(this->a0);
	this->a1.setPosition(930, 300); this->b1.loadFromFile("Media/perete_dreapta.png"); this->a1.setTexture(this->b1); this->pereti_time.push_back(this->a1);
	this->a2.setPosition(330, 300); this->b2.loadFromFile("Media/margine_sus.png"); this->a2.setTexture(this->b2); this->pereti_time.push_back(this->a2);
	this->a3.setPosition(330, 600); this->b3.loadFromFile("Media/margine_sus.png"); this->a3.setTexture(this->b3); this->pereti_time.push_back(this->a3);

	this->a4.setPosition(360, 360); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(360, 480); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(870, 360); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(870, 480); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(600, 330); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(600, 510); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(630, 330); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);
	this->a4.setPosition(630, 510); this->b4.loadFromFile("Media/3_verticala.png"); this->a4.setTexture(this->b4); this->pereti_time.push_back(this->a4);

	this->a5.setPosition(360, 360); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(360, 540); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(810, 360); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(810, 540); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);

	this->a5.setPosition(480, 360); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(480, 540); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(690, 360); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);
	this->a5.setPosition(690, 540); this->b5.loadFromFile("Media/3_orizontala.png"); this->a5.setTexture(this->b5); this->pereti_time.push_back(this->a5);

	this->a6.setPosition(600, 450); this->b6.loadFromFile("Media/2_orizontala.png"); this->a6.setTexture(this->b6); this->pereti_time.push_back(this->a6);

	this->a7.setPosition(540, 450); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);
	this->a7.setPosition(540, 390); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);
	this->a7.setPosition(540, 510); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);

	this->a7.setPosition(690, 450); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);
	this->a7.setPosition(690, 390); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);
	this->a7.setPosition(690, 510); this->b7.loadFromFile("Media/1x1.png"); this->a7.setTexture(this->b7); this->pereti_time.push_back(this->a7);

	this->a8.setPosition(750, 480); this->b8.loadFromFile("Media/3_orizontala.png"); this->a8.setTexture(this->b8); this->pereti_time.push_back(this->a8);
	this->a8.setPosition(420, 480); this->b8.loadFromFile("Media/3_orizontala.png"); this->a8.setTexture(this->b8); this->pereti_time.push_back(this->a8);

	this->a8.setPosition(750, 420); this->b8.loadFromFile("Media/3_orizontala.png"); this->a8.setTexture(this->b8); this->pereti_time.push_back(this->a8);
	this->a8.setPosition(420, 420); this->b8.loadFromFile("Media/3_orizontala.png"); this->a8.setTexture(this->b8); this->pereti_time.push_back(this->a8);


}
void Game::render_pereti1(sf::RenderTarget& target)
{
	for (auto& e : this->pereti_time)
	{
		target.draw(e);
	}
}
void Game::init_knight()
{
	this->textura1.loadFromFile("Media/right.png");
	this->knight.setTexture(this->textura1);
	this->knight.setPosition(620, 425);
	this->knight_aux.setTexture(this->textura1);
	this->knight_aux.setPosition(0, 0);
	this->knight.setScale(sf::Vector2f(1.f, 1.f));
}
void Game::update_knight()
{
	int i;
	this->aux = false;


	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		this->knight_aux.setPosition(this->knight.getPosition().x, this->knight.getPosition().y - 1);
		this->textura1.loadFromFile("Media/up.png");
		this->knight.setTexture(this->textura1);
		for (int i = 0; i < size(pereti_time); i++)
			if (this->pereti_time[i].getGlobalBounds().intersects(this->knight_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->knight.move(0, -1);
		}

	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		this->textura1.loadFromFile("Media/down.png");
		this->knight.setTexture(this->textura1);
		this->knight_aux.setPosition(this->knight.getPosition().x, this->knight.getPosition().y + 1);
		for (int i = 0; i < size(pereti_time); i++)
			if (this->pereti_time[i].getGlobalBounds().intersects(this->knight_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->knight.move(0, 1);
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		this->textura1.loadFromFile("Media/right.png");
		this->knight.setTexture(this->textura1);
		this->knight_aux.setPosition(this->knight.getPosition().x + 1, this->knight.getPosition().y);
		for (int i = 0; i < size(pereti_time); i++)
			if (this->pereti_time[i].getGlobalBounds().intersects(this->knight_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->knight.move(1, 0);
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		this->textura1.loadFromFile("Media/left.png");
		this->knight.setTexture(this->textura1);
		this->knight_aux.setPosition(this->knight.getPosition().x - 1, this->knight.getPosition().y);
		for (int i = 0; i < size(pereti_time); i++)
			if (this->pereti_time[i].getGlobalBounds().intersects(this->knight_aux.getGlobalBounds()))
			{
				this->aux = true;
				break;
			}
		if (aux == false)
		{
			this->knight.move(-1, 0);
		}
	}

	int x = timp_checkpoint();
	if (x - timp > 1000)
	{
		this->puncte=puncte + 1;
		this->timp = timp_checkpoint();
	}
	for (int i = 0; i < 2; i++)
		if (this->knight.getGlobalBounds().intersects(this->dragoni[i].getGlobalBounds()))
		{
			sleep(1);
			this->UpdateTopScore();
			this->dragoni.clear();
			this->init_dragoni();
			this->init_knight();
			this->sfarsit_joc_time = true;;
		}
}
void Game::render_knight(sf::RenderTarget& target)
{
	target.draw(this->knight);
}

int Game::timp_checkpoint() {
	return duration_cast<milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

void Game::init_dragoni()
{
	this->d1.loadFromFile("Media/dragon_rosu.png"); this->dragon.setTexture(this->d1); this->dragon.setPosition(330, 450); this->dragoni.push_back(dragon);
	this->d2.loadFromFile("Media/dragon_verde.png"); this->dragon.setTexture(this->d2); this->dragon.setPosition(900, 450); this->dragoni.push_back(dragon);
	this->d3.loadFromFile("Media/fantoma_rosie.png"); this->dragon_aux.setTexture(this->d3); this->dragon_aux.setPosition(450.5, 450.5);
}
void Game::render_dragoni(sf::RenderTarget& target)
{
	for (auto& e : this->dragoni)
	{
		target.draw(e);
	}
}

void Game::update_pozitie_dragon_rosu()
{
	this->dragon_aux.setPosition(this->dragoni[0].getPosition().x, this->dragoni[0].getPosition().y);


	this->aux = false;
	this->dragon_aux.move(0, mutare_pixeli_dragon);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[0] = true;
	}
	this->dragon_aux.move(0, -mutare_pixeli_dragon);

	this->aux = false;
	this->dragon_aux.move(0, -mutare_pixeli_dragon);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[1] = true;
	}
	this->dragon_aux.move(0, mutare_pixeli_dragon);

	this->aux = false;
	this->dragon_aux.move(mutare_pixeli_dragon, 0);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[2] = true;
	}
	this->dragon_aux.move(-mutare_pixeli_dragon, 0);



	this->aux = false;
	this->dragon_aux.move(-mutare_pixeli_dragon, 0);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_rosu[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_rosu[3] = true;
	}
	this->dragon_aux.move(mutare_pixeli_dragon, 0);

}
void Game::update_rosu_d()
{
	this->contor = 0;
	this->update_pozitie_dragon_rosu();



	for (int i = 0; i < 4; i++)
		if (vector_miscare_rosu[i] == true) { this->valori_rand_rosu[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_rosu[i] = -1;

	if (aux_miscare_rosu == 0) this->valori_rand_rosu[1] = -1;
	else if (aux_miscare_rosu == 1) this->valori_rand_rosu[0] = -1;
	else if (aux_miscare_rosu == 2) this->valori_rand_rosu[3] = -1;
	else this->valori_rand_rosu[2] = -1;

	this->get_positions1(0);

	if ((vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == false) ||
		(vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true))
	{
		this->k = aux_miscare_rosu;
	}
	else
		if (urmarire == true)
		{
			if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_dragon < poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 0;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_dragon >= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 2;

			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_dragon > poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 3;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_dragon <= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 0;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_dragon > poz_y_knight && poz_x_knight > poz_x_dragon) this->k = 1;
			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_dragon <= poz_y_knight && poz_x_knight <= poz_x_dragon) this->k = 3;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_dragon > poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 1;
			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_dragon <= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 2;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_y_dragon > poz_y_knight - 0) this->k = 1;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_y_dragon < poz_y_knight + 0) this->k = 0;

			else if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_y_dragon > poz_y_knight - 0) this->k = 1;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_y_dragon < poz_y_knight + 0) this->k = 0;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == false && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;






			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == true && vector_miscare_roz[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;

			else goto red;
		}

		else
		{
		red:
			switch (contor)
			{
			case 1:
				if (vector_miscare_rosu[0] == true) this->k = 0;
				else if (vector_miscare_rosu[1] == true) this->k = 1;
				else if (vector_miscare_rosu[2] == true) this->k = 2;
				else this->k = 3;
				break;
			case 2:
				if (vector_miscare_rosu[0] == true && vector_miscare_rosu[1] == true && vector_miscare_rosu[2] == false && vector_miscare_rosu[3] == false)
				{
					if (aux_miscare_rosu == 0) { this->k = 0; }
					else if (aux_miscare_rosu == 1) { this->k = 1; }
				}
				if (vector_miscare_rosu[0] == false && vector_miscare_rosu[1] == false && vector_miscare_rosu[2] == true && vector_miscare_rosu[3] == true)
				{
					if (aux_miscare_rosu == 2) { this->k = 2; }
					else if (aux_miscare_rosu == 3) { this->k = 3; }
				}
				else
				{
					if (aux_miscare_rosu == 0) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_rosu[i] == true && i != 1)
							{
								this->k = i; break;
							}
						}
					}
					else if (aux_miscare_rosu == 1) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_rosu[i] == true && i != 0)
							{
								this->k = i; break;
							}
						}
					} if (aux_miscare_rosu == 2) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_rosu[i] == true && i != 3)
							{
								this->k = i; break;
							}
						}
					} if (aux_miscare_rosu == 3) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_rosu[i] == true && i != 2)
							{
								this->k = i; break;
							}
						}
					}

				}
				break;

			case 3:
				if (aux_miscare_rosu == 0)
				{
					this->k = rand() % 4;
					while (k == 1 || vector_miscare_rosu[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_rosu == 1)
				{
					this->k = rand() % 4;
					while (k == 0 || vector_miscare_rosu[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_rosu == 2)
				{
					this->k = rand() % 4;
					while (k == 3 || vector_miscare_rosu[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_rosu == 3)
				{
					this->k = rand() % 4;
					while (k == 2 || vector_miscare_rosu[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				break;
			case 4: this->k = rand() % 4;
				break;
			default:break;


			}
		}



	this->aux_miscare_rosu = k;
	this->urmarire = false;

	if (k == 0)
		this->dragoni[0].move(0, pixel);
	else if (k == 1)
		this->dragoni[0].move(0, -pixel);
	else if (k == 2)
		this->dragoni[0].move(pixel, 0);
	else if (k == 3)
		this->dragoni[0].move(-pixel, 0);


}

void Game::update_pozitie_dragon_verde()
{
	this->dragon_aux.setPosition(this->dragoni[1].getPosition().x, this->dragoni[1].getPosition().y);


	this->aux = false;
	this->dragon_aux.move(0, mutare_pixeli_dragon);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[0] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[0] = true;
	}
	this->dragon_aux.move(0, -mutare_pixeli_dragon);

	this->aux = false;
	this->dragon_aux.move(0, -mutare_pixeli_dragon);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[1] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[1] = true;
	}
	this->dragon_aux.move(0, mutare_pixeli_dragon);

	this->aux = false;
	this->dragon_aux.move(mutare_pixeli_dragon, 0);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[2] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[2] = true;
	}
	this->dragon_aux.move(-mutare_pixeli_dragon, 0);



	this->aux = false;
	this->dragon_aux.move(-mutare_pixeli_dragon, 0);
	for (int i = 0; i < size(pereti_time); i++)
		if (pereti_time[i].getGlobalBounds().intersects(dragon_aux.getGlobalBounds()))
		{
			this->aux = true;
			this->vector_miscare_verde[3] = false;
			break;
		}
	if (aux == false)
	{
		this->vector_miscare_verde[3] = true;
	}
	this->dragon_aux.move(mutare_pixeli_dragon, 0);

}
void Game::update_verde_d()
{
	this->contor = 0;
	this->update_pozitie_dragon_verde();



	for (int i = 0; i < 4; i++)
		if (vector_miscare_verde[i] == true) { this->valori_rand_verde[i] = rand() % 1000; this->contor = contor + 1; }
		else this->valori_rand_verde[i] = -1;

	if (aux_miscare_verde == 0) this->valori_rand_verde[1] = -1;
	else if (aux_miscare_verde == 1) this->valori_rand_verde[0] = -1;
	else if (aux_miscare_verde == 2) this->valori_rand_verde[3] = -1;
	else this->valori_rand_verde[2] = -1;

	this->get_positions1(1);

	if ((vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == false) ||
		(vector_miscare_verde[0] == false && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true))
	{
		this->k = aux_miscare_verde;
	}
	else
		if (urmarire == true)
		{
			if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_dragon < poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 0;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_dragon >= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 2;

			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_dragon > poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 3;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_dragon <= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 0;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_dragon > poz_y_knight && poz_x_knight > poz_x_dragon) this->k = 1;
			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_dragon <= poz_y_knight && poz_x_knight <= poz_x_dragon) this->k = 3;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_dragon > poz_y_knight && poz_x_knight < poz_x_dragon) this->k = 1;
			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_dragon <= poz_y_knight && poz_x_knight >= poz_x_dragon) this->k = 2;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_y_dragon > poz_y_knight - 0) this->k = 1;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_y_dragon < poz_y_knight + 0) this->k = 0;

			else if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_y_dragon > poz_y_knight - 0) this->k = 1;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_y_dragon < poz_y_knight + 0) this->k = 0;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == false && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;






			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true && poz_x_knight - 0 > poz_x_dragon) this->k = 2;
			else if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == true && vector_miscare_roz[3] == true && poz_x_knight + 0 < poz_x_dragon) this->k = 3;

			else goto red;
		}

		else
		{
		red:
			switch (contor)
			{
			case 1:
				if (vector_miscare_verde[0] == true) this->k = 0;
				else if (vector_miscare_verde[1] == true) this->k = 1;
				else if (vector_miscare_verde[2] == true) this->k = 2;
				else this->k = 3;
				break;
			case 2:
				if (vector_miscare_verde[0] == true && vector_miscare_verde[1] == true && vector_miscare_verde[2] == false && vector_miscare_verde[3] == false)
				{
					if (aux_miscare_verde == 0) { this->k = 0; }
					else if (aux_miscare_verde == 1) { this->k = 1; }
				}
				if (vector_miscare_verde[0] == false && vector_miscare_verde[1] == false && vector_miscare_verde[2] == true && vector_miscare_verde[3] == true)
				{
					if (aux_miscare_verde == 2) { this->k = 2; }
					else if (aux_miscare_verde == 3) { this->k = 3; }
				}
				else
				{
					if (aux_miscare_verde == 0) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_verde[i] == true && i != 1)
							{
								this->k = i; break;
							}
						}
					}
					else if (aux_miscare_verde == 1) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_verde[i] == true && i != 0)
							{
								this->k = i; break;
							}
						}
					} if (aux_miscare_verde == 2) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_verde[i] == true && i != 3)
							{
								this->k = i; break;
							}
						}
					} if (aux_miscare_verde == 3) {
						for (int i = 0; i < 4; i++) {
							if (vector_miscare_verde[i] == true && i != 2)
							{
								this->k = i; break;
							}
						}
					}

				}
				break;

			case 3:
				if (aux_miscare_verde == 0)
				{
					this->k = rand() % 4;
					while (k == 1 || vector_miscare_verde[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_verde == 1)
				{
					this->k = rand() % 4;
					while (k == 0 || vector_miscare_verde[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_verde == 2)
				{
					this->k = rand() % 4;
					while (k == 3 || vector_miscare_verde[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				if (aux_miscare_verde == 3)
				{
					this->k = rand() % 4;
					while (k == 2 || vector_miscare_verde[k] == false)
					{
						this->k = rand() % 4;
					}
				}
				break;
			case 4: this->k = rand() % 4;
				break;
			default:break;


			}
		}



	this->aux_miscare_verde = k;
	this->urmarire = false;

	if (k == 0)
		this->dragoni[1].move(0, pixel);
	else if (k == 1)
		this->dragoni[1].move(0, -pixel);
	else if (k == 2)
		this->dragoni[1].move(pixel, 0);
	else if (k == 3)
		this->dragoni[1].move(-pixel, 0);


}



