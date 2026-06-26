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
sf::IntRect loadFrame(int lastFrame,std::string frameName,
    std::vector<sf::IntRect>Frames,std::string file){
   json info;
   std::ifstream data(file);
   data>>info;
   for(auto i=0;i<lastFrame;++i){
     std::string filename=frameName+std::to_string(i)+")";																																																																							
  	
  	int x=data["textures"][filename]["x"].get<int>();																																																																																																																																															
 	 int y=data["textures"][filename]["y"].get<int>();
	  int w=data["textures"][filename]["w"].get<int>();
	  int h=data["textures"][filename]["h"].get<int>();
	  Frames.push_back(sf::IntRect(x,y,w,h));
											
}
 const std::vector<sf::IntRect>*f;
 f=&Frames;
 return f;
}																																	
int main(){

	sf::RenderWindow window(sf::VideoMode(420,720),"plane");	
	
	sf::Texture texture;
	texture.loadFromFile("plane.png");
	texture.setSmooth(true);
	std::ifstream jsFile("plane.json");
	json data;
	jsFile >>data;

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
 sf::Vector2f velocity(0.0f,0.0f);
 sf::Vector2f worldPos;
 float gravity =0.1f;
 bool isTouch=false;
 bool isShoot=false;
 bool isDraw=false;
 float bulletSpeed=8.1f;
  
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
	for(int i=1;i<3;++i){
	std::string frameName="Fly ("+std::to_string(i)+")";	
	int x= data["textures"][frameName]["x"].get<int>();			
	int y= data["textures"][frameName]["y"].get<int>();
	int w= data["textures"][frameName]["w"].get<int>();
	int h= data["textures"][frameName]["h"].get<int>();
	fly.push_back(sf::IntRect(x,y,w,h));
	}
	//loop shoot
	for(int i=1;i<6;++i){
	 std::string frameName="Shoot ("+std::to_string(i)+")";
	 int x=data["textures"][frameName]["x"].get<int>();
	 int y=data["textures"][frameName]["y"].get<int>();
	 int w=data["textures"][frameName]["w"].get<int>();
	 int h=data["textures"][frameName]["h"].get<int>();
	 shoot.push_back(sf::IntRect(x,y,w,h)); 	
	}
	//loop bullet
	for(int i=1;i<6;++i){
	 std::string frameName="Bullet ("+std::to_string(i)+")";
	 int x=data["textures"][frameName]["x"].get<int>();
	 int y=data["textures"][frameName]["y"].get<int>();
	 int w=data["textures"][frameName]["w"].get<int>();
	 int h=data["textures"][frameName]["h"].get<int>();
	 Bullet.push_back(sf::IntRect(x,y,w,h)); 	
	}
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
	    
	    sf::Vector2f starPos(sprite.getPosition().x+54,sprite.getPosition().y+30);
	    ActiveBullet.push_back(std::make_unique<BulletEntity>(texture,Bullet[0],starPos));
	  }	
	}
	if(event.type==sf::Event::TouchEnded){
		isTouch=false;
		isShoot=false;
	}	
	}
	//handle touch input
	if(isTouch){
		shootBt.setFillColor(sf::Color(242,0,0));
		currentAnimation=&shoot;
		sprite.setTextureRect((*currentAnimation)[1]);
	}
	else{
		shootBt.setFillColor(sf::Color(84,195,66));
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
	//remove bullets 
	ActiveBullet.erase(
	std::remove_if(ActiveBullet.begin(),
	ActiveBullet.end(),[](const std::unique_ptr<BulletEntity>&b){
	return !b->isActive;}),
	ActiveBullet.end());	
	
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
	 
	 if(ene->sprite.getPosition().x<=200){
	 	ene->isActive=false;					
	 }						
	}
	
	EnemyPlane.erase(std::remove_if(
	EnemyPlane.begin(),EnemyPlane.end(),[](const std::unique_ptr<PlaneWar>&b){
	return !b->isActive;}),
	EnemyPlane.end());
			
	
	window.clear(sf::Color(89,123,200));
	
	window.draw(sprite);
	for(const auto & b :ActiveBullet){
	window.draw(b->sprite);
	}
	if(isDraw){
	for(const auto&en :EnemyPlane){
	window.draw(en->sprite);
	}}
	window.draw(shootBt);
	window.display();
	}
	return 0;
}