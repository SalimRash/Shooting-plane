#include <iostream>
#include <fstream>
#include <memory>
#include <random>
#include <SFML/Graphics.hpp>
#include "json.hpp"

using json =nlohmann::json;

struct AnimationFrame{
 sf::IntRect rect;	
};

struct BulletEntity{

sf::Sprite sprite;
bool isActive =true;
bool isHit=true;
int currentFrame=0;
sf::Clock gameClock;
float frameTime=0.8f;


BulletEntity(sf::Texture&texture,sf::IntRect textureRect,
			 sf::Vector2f starPos){
				 																																																																			
		sprite.setTexture(texture);
		sprite.setTextureRect(textureRect);
		sprite.setOrigin(textureRect.width/2.f,textureRect.height/2.f);
		sprite.setPosition(starPos);
		sprite.setScale(0.2f,0.2f);
		}

void animate(const std::vector<sf::IntRect>&bulletFrame){
 if(gameClock.getElapsedTime().asSeconds()>=frameTime){
 	currentFrame++;
 if(currentFrame>=bulletFrame.size()){
 		currentFrame=0;
 }
 sprite.setTextureRect(bulletFrame[currentFrame]);	
 gameClock.restart();		
 }
}
 																										
};

struct PlaneWar{

sf::Sprite sprite;
bool isActive=true;
  
   PlaneWar(sf::Texture&texure,sf::IntRect intRect,
   		 sf::Vector2f planePos){
    sprite.setTexture(texure);
    sprite.setTextureRect(intRect);
    sprite.setPosition(planePos); 
    //sprite.setScale(-0.1f ,0.1f);  																																																																																																		
	}												
};

enum screen{
	HOME,
	MAIN,
	SHOP,
	GAMEOVER
	
};

//function to load image
void  loadFrame(int fristFrame,int lastFrame,std::string frameName,
    std::vector<sf::IntRect>&Frames,const json&data){
   
   for(auto i=fristFrame;i<lastFrame;++i){
     std::string filename=frameName+std::to_string(i)+")";																																																																							
  	
  	int x=data["textures"][filename]["x"].get<int>();																																																																																																																																															
 	 int y=data["textures"][filename]["y"].get<int>();
	  int w=data["textures"][filename]["w"].get<int>();
	  int h=data["textures"][filename]["h"].get<int>();
	  Frames.push_back(sf::IntRect(x,y,w,h));
											
}
}
//load and draw text
void loadDrawText(sf::RenderWindow&window,std::string text,sf::Font&font,float size ,sf::Vector2i pos,sf::Color cl){
    
    sf::Font fontt;
    //fontt.loadFromFile(font);
    
    sf::Text txt;
    txt.setFont(font);
    txt.setString(text);
    txt.setCharacterSize(size);
    txt.setPosition(pos.x,pos.y);
    txt.setFillColor(cl);
    window.draw(txt);
}


////////////////////////////////
///////////////////////////////
//////////MAIN 
																																																																		
int main(){

	sf::RenderWindow window(sf::VideoMode(420,720),"plane");	
	
	sf::Texture texture;
	texture.loadFromFile("plane.png");
	texture.setSmooth(true);
	std::ifstream jsFile("plane.json");
	
//load font	
sf::Font font;
font.loadFromFile("Eracake.otf");

std::string txt="Score : ";		
	json data;
	jsFile >>data;

//score txt 
sf::Text score_txt;
score_txt.setFont(font);
score_txt.setCharacterSize(30.f);
score_txt.setPosition(20,20);
score_txt.setFillColor(sf::Color(0,0,0));

//coin txt
sf::Text coin_txt;
coin_txt.setFont(font);
coin_txt.setCharacterSize(35.f);
coin_txt.setPosition(20,20);
coin_txt.setFillColor(sf::Color(0,0,0));

//score effects
sf::Text scoreAn;
scoreAn.setFont(font);
scoreAn.setCharacterSize(30.f);
scoreAn.setPosition(100,400);
scoreAn.setFillColor(sf::Color(0,0,0));
 //initilization of bullet struc	
 std::vector<std::unique_ptr<BulletEntity>> ActiveBullet;
 std::vector<std::unique_ptr<PlaneWar>> EnemyPlane;

 //random number
  std::random_device rd;
  std:: mt19937 gen(rd());
  std:: uniform_real_distribution<float>numberX(600.f,706.f);
  std:: uniform_real_distribution<float>numberY(100.f,400.f);
  std:: uniform_int_distribution<int>enemIndex(0,3);
//state initiliztion   
screen state;
state=GAMEOVER; 
 
 std::string CurrentState="MAIN";
                   
 sf::Vector2f velocity(0.0f,0.0f);
 sf::Vector2f worldPos;
 sf::Vector2i pos(100,400);
 float gravity =0.1f;
 bool isTouch=false;
 bool isShoot=false;
 bool isDraw=false;
 int  score=10;
 int  scoreAnim=0;//score animation;
 float bulletSpeed=5.1f;
  
 sf::CircleShape shootBt(30.f);
 shootBt.setFillColor(sf::Color(84,195,66));
 shootBt.setOutlineColor(sf::Color(204,255,102));
 shootBt.setPosition(300,500);
 	
 			
	std::vector<sf::IntRect> fly;
	std::vector<sf::IntRect> shoot;
	std::vector<sf::IntRect> Bullet;
	std::vector<sf::IntRect> Enemys;
	
	std::vector<sf::IntRect>*currentAnimation=&fly;
	//enemy color
	std::vector<std::string>enemyColor={"red","pink","yellow","blue"};
	
	//loadFrame(3,"Fly (",fly,jsFile);
	
	//loop fly
	loadFrame(1,3,"Fly (",fly,data);	
	//loop shoot
	loadFrame(1,6,"Shoot (",shoot,data);
	//loop bullet
	loadFrame(1,6,"Bullet (",Bullet,data);

	//loo for enemys
	for(const std::string color:enemyColor){
		std::string frameName="plane_1_"+color;
		int x=data["textures"][frameName]["x"].get<int>();
		int y=data["textures"][frameName]["y"].get<int>();
		int w=data["textures"][frameName]["w"].get<int>();
		int h=data["textures"][frameName]["h"].get<int>();
		Enemys.push_back(sf::IntRect(x,y,w,h));
	}
	sf::Sprite sprite;
	sprite.setTexture(texture);
	sprite.setTextureRect((*currentAnimation)[1]);
	sprite.setPosition(100,100);		
	sprite.setScale(0.2f,0.2f);
	


	float frameTime=0.1f;
	sf::Clock gameClock;
	sf::Clock spwEnemy;	
	int currentFrame=0;
	float spwnDelay=1.0f;
	
	//animation data
	float count_delay=0.2f;
	sf::Clock counts;
				
	while(window.isOpen()){
	sf::Event event;
	//generate numbers
	float posX=numberX(gen);
	float posY=numberY(gen);
	int   enemyIndex=enemIndex(gen);
	 
	while(window.pollEvent(event)){
					
	 if(event.type==sf::Event::Closed){
	 	window.close();}			
			
	
	if(event.type==sf::Event::TouchBegan){
	  sf::Vector2i rawPos(event.touch.x,event.touch.y);
	  worldPos=window.mapPixelToCoords(rawPos);
	  
	  if(shootBt.getGlobalBounds().contains(worldPos.x,worldPos.y)){
	    isTouch=true;
	    isShoot=true;
	    
	    }	
	}
	if(event.type==sf::Event::TouchEnded){
		isTouch=false;
		isShoot=false;
		
	}	
	}
	//handle state
	if(state==MAIN){
	//handle touch input
	if(isTouch){
		shootBt.setFillColor(sf::Color(242,0,0));
		currentAnimation=&shoot;
		sprite.setTextureRect((*currentAnimation)[1]);
	}
	else{
		shootBt.setFillColor(sf::Color(84,195,66));
	}
	if(isShoot){
	    sf::Vector2f starPos(sprite.getPosition().x+54,sprite.getPosition().y+35);
	    ActiveBullet.push_back(std::make_unique<BulletEntity>(texture,Bullet[0],starPos));
	  
	}
	//animate sprite
	if(gameClock.getElapsedTime().asSeconds()>=frameTime){
	   currentFrame++; 
	  if(currentFrame>=fly.size()){
	  	currentFrame=0;
	  }
	  
	  sprite.setTextureRect(fly[currentFrame]);
	  //bullSprite.setTextureRect(Bullet[currentFrame]);
	  gameClock.restart();
	  	 	
	}
	//move bullet
	for(auto &bullet :ActiveBullet){
		
		bullet->sprite.move(bulletSpeed,0.0f);
		bullet->animate(Bullet);
		//cheak boundary
		if(bullet->sprite.getPosition().x>=450.f){
			bullet->isActive=false;
		}
							
			
	}
				
	
	//player velocty 
	if(sprite.getPosition().y<300){
	   velocity.y+=gravity;
	}
	if(sprite.getPosition().y>=300){
		velocity.y-=gravity;
	}
	
	sprite.move(0,velocity.y);
	
	//create enemy
	if(spwEnemy.getElapsedTime().asSeconds()>=spwnDelay){
		sf::Vector2f stPos(posX,posY);
		auto enemy =std::make_unique<PlaneWar>(texture,Enemys[enemyIndex],stPos);
		enemy->sprite.setScale(-0.1f,0.1f);
		EnemyPlane.push_back(std::move(enemy));	
		isDraw=true;
	
	spwEnemy.restart();
	}
	
	//move enemys
	for(auto &ene :EnemyPlane){
	 
	 ene->sprite.move(-3.0f,0.0f);	
	 
	 if(ene->sprite.getPosition().x<=-2){
	 	ene->isActive=false;					
	 }						
	}
	// coll
	for(auto &ene :EnemyPlane){
		for(auto &bull : ActiveBullet){
			
		if(ene->sprite.getGlobalBounds().intersects(bull->sprite.getGlobalBounds())){
			ene->isActive=false;
			ene->isActive=false;
			score+=1;
		}
		}
	}
	//remove plane
	EnemyPlane.erase(std::remove_if(
	EnemyPlane.begin(),EnemyPlane.end(),[](const std::unique_ptr<PlaneWar>&b){
	return !b->isActive;}),
	EnemyPlane.end());
	
    //remove bullets 
	ActiveBullet.erase(
	std::remove_if(ActiveBullet.begin(),
	ActiveBullet.end(),[](const std::unique_ptr<BulletEntity>&b){
	return !b->isActive;}),
	ActiveBullet.end());				

	//update score
	score_txt.setString(txt+std::to_string(score));
    }	
	if(state==GAMEOVER){
	
	}						
	window.clear(sf::Color(89,123,200));
	
	
	if(state==MAIN){
	window.draw(sprite);
	for(const auto & b :ActiveBullet){
	window.draw(b->sprite);
	}
	if(isDraw){
	for(const auto&en :EnemyPlane){
	window.draw(en->sprite);
	}}
	window.draw(shootBt);
	window.draw(score_txt);
	}
	if(state==HOME){
		
	}
	if(state==GAMEOVER){
	  
	 loadDrawText(window,"GAME OVER",font,40,sf::Vector2i(100,300),sf::Color::Red);
	 window.draw(score_txt);
	 if(scoreAnim<score&&counts.getElapsedTime().asSeconds()>=count_delay){
	 	
	 	scoreAnim+=1;
	 	counts.restart();
	 }
	 if (scoreAnim==score){
	 	
	}
	scoreAn.setString("Total "+std::to_string(scoreAnim));
	window.draw(scoreAn);
	}
	if(state==SHOP){
	
	}
										
	window.display();
	}
	return 0;
}