


#pragma warning(disable : 26495) //отключение предупреждения для неинциализированных переменных для внешних файлов
#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <ctime>
#include <cmath>
using std::cout;
using std::endl;

struct BackgroundCloud {
	sf::Sprite sprite;
	float speed = 0.f;
};


class Bird_enemy {
private:
	sf::Sprite sprite;
	float speed;
	int direction; //-1 or 1
	float hitboxFactor;
public:
	Bird_enemy(float y, float speed, int direction, int birdType, const sf::Texture& texture, float hitboxFactor = 0.8f) : speed(speed), direction(direction), hitboxFactor(hitboxFactor){
		sprite.setTexture(texture);
		float birdWidth = 478.f;
		float birdHeight = 299.f;


		int textureX = static_cast<int>(static_cast<float>(birdType) * (birdWidth+100));
		sprite.setTextureRect(sf::IntRect(textureX, 0, static_cast<int>(birdWidth), static_cast<int>(birdHeight)));
		sprite.setOrigin(birdWidth / 2.f, birdHeight / 2.f);

		if (direction == 1) {
			sprite.setPosition(-100.f, y);
			sprite.setScale(0.5f, 0.5f);
		}
		else {
			sprite.setPosition(1000.f, y);
			sprite.setScale(-0.5f, 0.5f);
		}

	}



	void ShowBirdHitbox(sf::RenderWindow& window) {
		sf::FloatRect rect = getBounds();
		//квадрат
		sf::RectangleShape shape;
		shape.setPosition(rect.left, rect.top);
		shape.setSize(sf::Vector2f(rect.width, rect.height));

		shape.setFillColor(sf::Color::Transparent);
		shape.setOutlineColor(sf::Color::Red);
		shape.setOutlineThickness(1.f);
		window.draw(shape);
	}



	sf::FloatRect getBounds() {
		sf::FloatRect hitbox;
		sf::FloatRect currentHitbox = sprite.getGlobalBounds();

		hitbox.width = currentHitbox.width * hitboxFactor;
		hitbox.height = currentHitbox.height * hitboxFactor;

		hitbox.left = currentHitbox.left + (currentHitbox.width - hitbox.width) / 2.f;
		hitbox.top = currentHitbox.top + (currentHitbox.height - hitbox.height) / 2.f;

		return hitbox;

	}

	void update(float dt) {
		sprite.move(speed * static_cast<float>(direction) * dt * 60.f, 0.f);
		//cout <<"X: " << sprite.getPosition().x <<"  Y: " << sprite.getPosition().y<< endl;
	}

	void draw(sf::RenderWindow& window) {
		window.draw(sprite);
	}


	int getDirection() const {
		return direction;
	}
	

	bool isOutOfBounds() const {
		if (direction == 1 && sprite.getPosition().x > 1050.f) return true;
		if (direction == -1 && sprite.getPosition().x < -150.f) return true;
		return false;
	}

};


class Chicken {
protected:
	float JumpPower;
	float speed;
	sf::Sprite sprite;
	const sf::Texture &plr_Texture;
	//---PHYSICS--//
	float velocityY = 0.f;
	float velocityX = 0.f;
	float gravity = 0.6f;
	bool isOnGround = false;
	bool SpaceIsPressed = false;
	float currentJumpPower;
	//bool Pressed_A_D = false;
public:
	Chicken(float JumpPower, float speed,const sf::Texture &plr_Texture) : JumpPower(JumpPower), speed(speed), plr_Texture(plr_Texture), currentJumpPower(JumpPower){
		sprite.setTexture(this->plr_Texture);
		sprite.setScale(0.5f, 0.5f);
		//sprite.setPosition(100.f, 100.f);
	}


	float getVelocity() const {
		return velocityY;
	}





	void ResetColissionWithPlatform(float Platform_top) {
		sf::FloatRect hitbox = getBounds();
		float peneration = (hitbox.top + hitbox.height) - Platform_top;

		sprite.setPosition(sprite.getPosition().x, sprite.getPosition().y - peneration);
		velocityY = 0.f;
		isOnGround = true;
	}

	void DrawChickenHitbox(sf::RenderWindow& window) const {
		sf::FloatRect rect = getBounds();
		//квадрат
		sf::RectangleShape shape;
		shape.setPosition(rect.left, rect.top);
		shape.setSize(sf::Vector2f(rect.width, rect.height));

		shape.setFillColor(sf::Color::Transparent);
		shape.setOutlineColor(sf::Color::Red);
		shape.setOutlineThickness(1.f);
		window.draw(shape);
	}
	void SetPosition(float x, float y) {
		sprite.setPosition(x, y);
	}

	void SetOnGround(bool state) {
		isOnGround = state;
		velocityY = 0.f;
	}

	void Knockback(int birdDirection) {
		velocityX = static_cast<float>(birdDirection) * 50.f;
		velocityY = -10;
		isOnGround = false;
	}

	void update() {
		
		//---MOVE---//
		velocityX *= 0.85f;

		bool isMovingPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::D);
		if (!SpaceIsPressed) {
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
				sprite.move(-speed, 0.f);
				sprite.setScale(-0.5f, 0.5f);
			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ) {
				sprite.move(speed, 0.f);
				sprite.setScale(0.5f, 0.5f);
			}
			else {
				//velocityX *= 0.85f;
				if (std::abs(velocityX) < 0.1f) velocityX = 0.f;
			}
			
		}
		sprite.move(velocityX, 0.f);

		float halWidth = sprite.getOrigin().x * 0.5f;
		if (sprite.getPosition().x - halWidth < 0.f) {
			sprite.setPosition(halWidth, sprite.getPosition().y);
		}
		if (sprite.getPosition().x + halWidth > 900) {
			sprite.setPosition(900 - halWidth, sprite.getPosition().y);
		}

		//---GRAVITY AND JUMP---//
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && isOnGround ) {
			if (isMovingPressed && !SpaceIsPressed) {
				velocityY = -JumpPower;
				isOnGround = false;
			}
			else if (!isMovingPressed) {
				SpaceIsPressed = true;
				if (currentJumpPower < JumpPower + 5.f) {
					currentJumpPower += 0.2f;
				}
			}
		}
		else {
			if (SpaceIsPressed) {
				SpaceIsPressed = false;
				velocityY = -currentJumpPower;
				currentJumpPower = JumpPower;
				isOnGround = false;
			}
		}
		//if (SpaceIsPressed && !sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ) {
		//	SpaceIsPressed = false;
		//	velocityY = -JumpPower;
		//}
		isOnGround = false;
		velocityY += gravity;
		
		sprite.move(0.f,velocityY);

	}

	bool SpaceIsPressedFunc() const {
		return SpaceIsPressed;

	}

	virtual void update_animation() {

	}

	sf::FloatRect getBodyBounds() const {
		sf::FloatRect hitbox;
		sf::FloatRect currentHitbox = sprite.getGlobalBounds();

		hitbox.width = currentHitbox.width;
		hitbox.height = currentHitbox.height * 0.8f;

		hitbox.left = currentHitbox.left + (currentHitbox.width - hitbox.width) / 2.f;
		hitbox.top = currentHitbox.top + (currentHitbox.height - hitbox.height) / 2.f;
		return hitbox;

	}

	sf::FloatRect getBounds() const{
		sf::FloatRect actualBounds = sprite.getGlobalBounds();
		sf::FloatRect hitbox;
		hitbox.width = actualBounds.width * 0.3f;
		hitbox.left = actualBounds.left + (actualBounds.width - hitbox.width) / 2.f;
		
		hitbox.height = 10.f;
		hitbox.top = ((actualBounds.top + actualBounds.height) - hitbox.height) - 50.f;
		return hitbox;
		
	}

	//std::string GetName() {
	//	return name;
	//}
	void draw(sf::RenderWindow&window) {
		window.draw(sprite);
	}


	virtual ~Chicken() = default;
};

class Basic_Chicken : public Chicken {
private:
	int currentFrame = 0;
	sf::Clock animClock;
	float frameduration = 0.15f; //сколько секунд длится 1 кадр
public:
	Basic_Chicken( float JumpPower, float speed, sf::Texture& plr_Texture ) : Chicken( JumpPower, speed, plr_Texture){
		sprite.setTextureRect(sf::IntRect(0, 0, 473, 373));
		sprite.setOrigin(473.f / 2.f, 373.f / 2.f);
	}
	void update_animation() override {
		const int frameW = 473;
		const int frameH = 373;


		if (!isOnGround) {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(frameW+100, 0, frameW , frameH + 100));
		}
		else if (SpaceIsPressedFunc()) {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(0, 0, frameW , frameH+100));
			//cout << "Pressed" << endl;

		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
			if (animClock.getElapsedTime().asSeconds() > frameduration) {
				currentFrame = (currentFrame + 1) % 2;
				int NewX = currentFrame * frameW + (100 * currentFrame - 1);

				sprite.setTextureRect(sf::IntRect(NewX , frameH+100, frameW, frameH+100));
				animClock.restart();
			}
			
		}
		else {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(0,(frameH+100)*2,frameW,(frameH+100)));
		}




	 }

};
class Dinosair_Chicken : public Chicken {
private:
	int currentFrame = 0;
	sf::Clock animClock;
	float frameduration = 0.15f; //сколько секунд длится 1 кадр
public:
	Dinosair_Chicken(float JumpPower, float speed, sf::Texture& plr_Texture) : Chicken(JumpPower, speed, plr_Texture) {
		sprite.setTextureRect(sf::IntRect(0, 0, 473, 473));
		sprite.setOrigin(473.f / 2.f, 373.f / 2.f);
	}
	void update_animation() override {
		const int frameW = 473;
		const int frameH = 373;
		

		if (SpaceIsPressedFunc()) {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(frameW + 100, 0, frameW, frameH + 100));

		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
			if (animClock.getElapsedTime().asSeconds() > frameduration) {
				currentFrame = (currentFrame + 1) % 2;
				int NewX = currentFrame * frameW + (100 * currentFrame - 1);

				sprite.setTextureRect(sf::IntRect(NewX, frameH + 100, frameW, frameH + 100));
				animClock.restart();
			}

		}
		else {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(0, 0, frameW, frameH+100));
		}

	}

};

class Chick : public Chicken {
private:
	int currentFrame = 0;
	sf::Clock animClock;
	float frameduration = 0.15f; //сколько секунд длится 1 кадр
public:
	Chick(float JumpPower, float speed, sf::Texture& plr_Texture) : Chicken(JumpPower, speed, plr_Texture) {
		sprite.setTextureRect(sf::IntRect(0, (223 + 100) * 2, 280, (223 + 100)));
		sprite.setOrigin(280.f / 2.f, 223.f / 2.f);
	}


	void update_animation() override {
		const int frameW = 280;
		const int frameH = 223;

		//cout << "dasdawd" << endl;
		if (!isOnGround) {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(frameW + 100, frameH+100, frameW, frameH + 100));
		}
		else if (SpaceIsPressedFunc()) {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(0, frameH + 100, frameW, frameH + 100));
			//cout << "Pressed" << endl;

		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
			if (animClock.getElapsedTime().asSeconds() > frameduration) {
				currentFrame = (currentFrame + 1) % 2;
				int NewX = currentFrame * frameW + (100 * currentFrame - 1);

				sprite.setTextureRect(sf::IntRect(NewX, 0, frameW, frameH + 100));
				animClock.restart();
			}

		}
		else {
			currentFrame = 0;
			sprite.setTextureRect(sf::IntRect(0, (frameH + 100) * 2, frameW, (frameH + 100)));
		}


	}
};
//////////////////////////////////////////////////////////

class Platform {
protected:
	sf::Sprite sprite;
public:
	Platform(float x, float y, const sf::Texture& texture,float scaleX = 1.f, float scaleY = 1.f) {
		sprite.setTexture(texture);
		sprite.setPosition(x, y);
		sprite.setScale(scaleX, scaleY);
	}
	void draw(sf::RenderWindow& window) {
		window.draw(sprite);
	}
	//возвращает границы платформы для физики курицы
	sf::FloatRect getBounds() {
		return sprite.getGlobalBounds();
	}

	virtual ~Platform() = default;
	
};
class Wood_Platform : public Platform {
public:
	Wood_Platform(float x, float y, const sf::Texture&texture, float scaleX = 1.f, float scaleY = 1.f) : Platform(x,y,texture,scaleX, scaleY) {}


};
class Cloud_Platform : public Platform {
public:
	Cloud_Platform(float x, float y, const sf::Texture& texture, float scaleX = 1.f, float scaleY = 1.f) : Platform(x, y, texture, scaleX, scaleY) {
		sprite.setColor(sf::Color(255, 255, 255, 200));
	}


};



class Game {
private:
	
	sf::Texture player_texture;
	Chicken* player = nullptr;
	sf::Texture Wood_texture;
	sf::Texture Cloud_texture;
	Platform** platforms;
	int index_platform;
	const int max_platforms = 5;
	int gameState = 1;
	//--For Choice Chicken: --//
	sf::Texture skinAtlasTexture;
	static const int total_skins = 3;
	sf::Sprite* SkinIcons;
	//
	const std::string chickenNames[total_skins] = {
		"Basic chicken",
		"Dinosair",
		"Chick"
	};
	//--for UI--//
	sf::Texture uiTexture;
	sf::Sprite PlayButtonSprite;
	sf::Clock ThreeTwoOne;
	//--Count--//
	sf::Font font;

	sf::Text countdownText;
	sf::Clock countdownClock;
	int countdownValue = 3;

	int current_chicken = 1;
	//--Level and background--//
	int Level = 0;
	std::vector<BackgroundCloud>bgClouds;
	sf::Clock bgClock;
	const int max_bg_clouds = 7;
	//---//
	sf::Clock GameClock;
	int GameCountdownValue = 0;
	const int GameMaxTime = 20;
	sf::Text GameCountdownText;
	////--//

	sf::Text GameEndText; //you win or you lose
	sf::Text blinking_text;
	sf::Clock effectClock; //timer
	//
	//--FOr emeny--//
	sf::Texture birdAtlasTexture;
	std::vector<Bird_enemy*> birds;
	sf::Clock birdSpawnClock;
	float timeToNextSpawn = 5.0f;
	const int totalBirdTypes = 3;
	//--//
	int coins = 188;
	sf::Text coinsText;
	sf::Text priceText;
	//---//
	bool unlockedSkins[total_skins] = { true, false, false };
public:
	Game() {
		platforms = new Platform*[max_platforms];
		for (int i = 0; i < max_platforms; i++) {
			platforms[i] = nullptr;
		}
		index_platform = 0;
		SkinIcons = new sf::Sprite[total_skins];
	}


	bool SetPlayer() {
		switch (current_chicken) {
		case 1: 
			if (!player_texture.loadFromFile("Images/Chicken/Chicken.png")) {
				cout << "Failed to load image" << endl;
				return false;
			}
			player = new Basic_Chicken( 12.f, 6.f, player_texture);
			break;
		
		case 2:
			if (!player_texture.loadFromFile("Images/Chicken/Dinosair.png")) {
				cout << "Failed to load image" << endl;
				return false;
			}
			player = new Dinosair_Chicken( 14.f, 6.f, player_texture);
			break;
		case 3:
			if (!player_texture.loadFromFile("Images/Chicken/Chick.png")) {
				cout << "Failed to load image" << endl;
				return false;
			}
			player = new Chick(9.f, 8.f, player_texture);
			break;
		default:
			cout << "Failed to add player in game" << endl;
			return false;
		}
		cout << "Player successfully added in game" << endl;
		return true;
	}
	void SpawnBird() {
		float randomY = static_cast<float>(rand() % 400 + 100);
		float LevelBonusSpeed = static_cast<float>(Level - 1) *0.5f;

		float randomSpeed = 3.f + static_cast<float>(rand() % 31)/10.f + LevelBonusSpeed;
		int randomDirection = rand() % 2 == 0 ? 1 : -1;
		int randomType = rand() % totalBirdTypes;
		float factor = (randomType == 0) ? 0.5f : 0.8f;
		timeToNextSpawn = std::max(2.f, 5.0f - static_cast<float>(Level - 1) * 0.3f);

		birds.push_back(new Bird_enemy(randomY, randomSpeed, randomDirection, randomType, birdAtlasTexture, factor));
		cout << "Bird spawned" << endl;

	}
	void UpdateBirds(float dt) {
		if (birdSpawnClock.getElapsedTime().asSeconds() >= timeToNextSpawn) {
			SpawnBird();
			birdSpawnClock.restart();
		}
		for (int i = 0; i < birds.size(); ) {
			birds[i]->update(dt);
			if (birds[i]->isOutOfBounds()) {
				delete birds[i];
				birds.erase(birds.begin() + i);
				cout << "delete bird" << endl;
			}
			else {
				i++;
			}
		}
	}


	bool SetPlatformImage() {
		if (!Wood_texture.loadFromFile("Images/Wood_Platform.png")) {
			cout << "Failed to load image wood" << endl;
			return false;
		}
		//if (!Wood_texture.loadFromFile("Images/Wood_Platform.png")) {
		//	cout << "Failed to load image wood" << endl;
		//	return false;
		//}ttt
		

		//--Clouds--//
		if (!Cloud_texture.loadFromFile("Images/Cloud.png")) {
			cout << "Failed to load image cloud" << endl;
			return false;

		}
		if (!birdAtlasTexture.loadFromFile("Images/Birds.png")) {
			cout << "Failed to load atlas birds" << endl;
			return false;
		}
		InitBackground();
		return true;
	}


	bool SetUiImage() {
		if (!uiTexture.loadFromFile("Images/PlayButton.png")) {
			return false;
		}
		PlayButtonSprite.setTexture(uiTexture);
		sf::Vector2u textureSize = uiTexture.getSize();
		PlayButtonSprite.setPosition(900.f / 2.f, 800.f / 2.f);
		PlayButtonSprite.setScale(0.5f, 0.3f);
		PlayButtonSprite.setOrigin(textureSize.x / 2.f, textureSize.y / 2.f);

		//loading Skins 
		if (!skinAtlasTexture.loadFromFile("Images/Chicken_Menu_Skins.png")) {
			cout << "Failed to load skins" << endl;
			return false;
		}

		float iconWidth = 226.f;
		float iconHeight = 198.f;
		for (int i = 0; i < total_skins; i++) {
			SkinIcons[i].setTexture(skinAtlasTexture);
			int textureX = static_cast<int>(static_cast<float>(i)*(iconWidth+30.f));

			SkinIcons[i].setTextureRect(sf::IntRect(textureX, 0 , static_cast<int>(iconWidth), static_cast<int>( iconHeight)));
			SkinIcons[i].setPosition(10.f +static_cast<float>( i )* (iconWidth + 20.f), 10.f);

			if (!unlockedSkins[i]) {
				SkinIcons[i].setColor(sf::Color(255, 100, 100, 180));
			}
			else if (current_chicken == i + 1) {
				SkinIcons[i].setColor(sf::Color(255, 255, 255, 255));
			}
			else {
				SkinIcons[i].setColor(sf::Color(255, 255, 255, 100));
			}


		}


		return true;
	}


	bool SetFont() {
		if (!font.loadFromFile("times.ttf")) {
			cout << "Failed to load font" << endl;
			return  false;
		}
		countdownText.setFont(font);
		countdownText.setCharacterSize(150);
		countdownText.setScale(5,5);
		countdownText.setFillColor(sf::Color::Magenta);
		countdownText.setStyle(sf::Text::Bold);
		//GAME COUNTDOWN TEXT
		GameCountdownText.setFont(font);
		GameCountdownText.setCharacterSize(50);
		GameCountdownText.setScale(1, 1);
		GameCountdownText.setFillColor(sf::Color::Black);
		GameCountdownText.setStyle(sf::Text::Bold);
		GameCountdownText.setPosition(700.f, 20.f);
		//Game end text
		GameEndText.setFont(font);
		GameEndText.setCharacterSize(50);
		GameEndText.setScale(1, 1);
		GameEndText.setStyle(sf::Text::Bold);
		GameEndText.setPosition(450.f, 400.f);
		GameEndText.setFillColor(sf::Color::White);
		//--press enter text
		blinking_text.setFont(font);
		blinking_text.setCharacterSize(24);
		blinking_text.setFillColor(sf::Color::White);
		blinking_text.setString("Press ENTER to return to menu");
		blinking_text.setFillColor(sf::Color(255, 255, 255, 255));
		sf::FloatRect bounds = blinking_text.getLocalBounds();
		blinking_text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
		blinking_text.setPosition(200.f, 500.f);
		//Coins
		coinsText.setFont(font);
		coinsText.setCharacterSize(24);
		coinsText.setFillColor(sf::Color::Yellow);
		coinsText.setPosition(20.f, 850.f);
		coinsText.setString("Coins: " + std::to_string(coins));
		coinsText.setOutlineColor(sf::Color::Black);
		coinsText.setOutlineThickness(2.f);
		//Skin coin text

		priceText.setFont(font);
		priceText.setCharacterSize(25);
		priceText.setFillColor(sf::Color::White);
		priceText.setOutlineColor(sf::Color::Black);
		priceText.setOutlineThickness(1.f);


		return true;
	}


	bool DoPlatform(int type,float x, float y, float scaleX = 1.f, float scaleY = 1.f) {

		if (index_platform >= max_platforms) {
			cout << "Platforms full" << endl;
			return false;
		}
		switch (type) {
		case 1: {
			platforms[index_platform] = new Platform(x, y, Wood_texture, scaleX, scaleY);
			break;
		}
		case 2: {
			platforms[index_platform] = new Platform(x, y, Wood_texture);
			break;
		}
		}

		
		
		index_platform++;
		return true;
	}

	void CheckColissionWithBirds() {
		if (player == nullptr) return;
		sf::FloatRect playerBounds = player->getBodyBounds();
		for (int i = 0; i < birds.size(); i++) {
			if (playerBounds.intersects(birds[i]->getBounds())) {
				cout << "touch" << endl;
				player->Knockback(birds[i]->getDirection());
				delete birds[i];
				birds.erase(birds.begin() + i);
				break;
			}
		}

	}

	void InitBackground() {
		bgClouds.clear();
		for (int i = 0; i < max_bg_clouds; i++) {
			BackgroundCloud cloud;
			cloud.sprite.setTexture(Cloud_texture);
			float x = static_cast<float>(rand() % 900);
			float y = static_cast<float>(rand() % 900);
			cloud.sprite.setPosition(x, y);
			float scale = 0.4f + static_cast<float>((rand() % 10)) / 10.f;
			cloud.sprite.setScale(scale, scale);
			int trasnpirency = rand() % 255;
			cloud.sprite.setColor(sf::Color(255, 255, 255, trasnpirency));
			cloud.speed = 0.5f + (rand() % 15) / 10.f;
			bgClouds.push_back(cloud);
			
		}
	}


	void UpdatePlayer(sf::RenderWindow& window) {
		if (player == nullptr) return;
		player->update();
		sf::FloatRect playerBounds = player->getBounds();
		for (int i = 0; i < index_platform; i++) {
			sf::FloatRect platformBounds = platforms[i]->getBounds();
			if (playerBounds.intersects(platformBounds) && player->getVelocity() >= 0.f) {
				player->ResetColissionWithPlatform(platformBounds.top);
				break;
			}
		}
		if (player->getBounds().top > 950.f) {
			ClearWorld();
			gameState = 3;
			GameEndText.setString("GAME OVER");
			GameEndText.setFillColor(sf::Color::Red);
			sf::FloatRect bounds = GameEndText.getLocalBounds();
			GameEndText.setOrigin(bounds.left + bounds.width/2.f, bounds.top + bounds.height/2.f);
			GameEndText.setPosition(450.f, 400.f);
			if (Level > 0) {
				Level--;
			}
			for (int i = 0; i < birds.size(); i++) {
				delete birds[i];
			}
			birds.clear();
			cout << "Current level: " << Level << endl;
			return;
		}
		player->update_animation();
	}


	void UpdateBackground() {
		//float dt = bgClock.restart().asSeconds();
		for (int i = 0; i < bgClouds.size(); i++) {
			bgClouds[i].sprite.move(bgClouds[i].speed, 0.f);
			if (bgClouds[i].sprite.getPosition().x > 950.f) {
				bgClouds[i].sprite.setPosition(-150.f, static_cast<float>(rand() % 400));

			}
			else if (bgClouds[i].sprite.getPosition().x < -150.f) {
				bgClouds[i].sprite.setPosition(950.f, static_cast<float>(rand() % 800));
			}
		}
	}


	void UpdateEndScreen() {
		float time = effectClock.getElapsedTime().asSeconds();
		float speed = 5.f;
		float alpha = ((std::sin(time * speed) + 1.0f) * 0.5f * 255.f);
		sf::Uint8 alphanew = static_cast<sf::Uint8>(alpha);

		blinking_text.setFillColor(sf::Color(255, 255, 255, alphanew));
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
			gameState = 1;
		}
		
	}


	void ClearWorld() {
		if (player != nullptr) {
			delete player;
			player = nullptr;
		}
		for (int i = 0; i < index_platform; i++) {
			if (platforms[i] != nullptr) {
				delete platforms[i];
				platforms[i] = nullptr;
			}
		}
		index_platform = 0;
		bgClouds.clear();
	}


	void StartLevel() {
		for (int i = 0; i < index_platform; i++) {
			if (platforms[i] != nullptr) {
				delete platforms[i];
				platforms[i] = nullptr;
			}
		}
		index_platform = 0;
		InitBackground();
		float x1 = static_cast<float>(rand() % 500 + 50);
		DoPlatform(1, x1, 500.f, 0.1f, 0.1f);
		float x2 = static_cast<float>(rand() % 500 + 50);
		DoPlatform(1, x2, 380.f, 0.1f, 0.1f);
		float x3 = static_cast<float>(rand() % 500 + 50);
		DoPlatform(1, x3, 250.f, 0.1f, 0.1f);
		float x4 = static_cast<float>(rand() % 500 + 50);
		DoPlatform(1, x4, 150.f, 0.1f, 0.1f);

		player->SetPosition(x1+30.f, 410.f);

		player->SetOnGround(true);

		GameCountdownValue = GameMaxTime;
		GameClock.restart();

	}


	void UpdateGameTimer() {
		if (GameClock.getElapsedTime().asSeconds() >= 1.f) {
			GameCountdownValue--;
			GameClock.restart();
			coins += 1;
			if (GameCountdownValue <= 0) {
				ClearWorld();
				gameState = 4;

				coins += 10;

				Level++;
				GameEndText.setString("You win! \n+10 coins for the victory!");
				GameEndText.setFillColor(sf::Color::Green);
				sf::FloatRect bounds = GameEndText.getLocalBounds();
				GameEndText.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
				cout << "you win!" << endl;
				coinsText.setString("Coins: " + std::to_string(coins));
				return;
			}
			
		}

		GameCountdownText.setString("Time: " + std::to_string(GameCountdownValue));
		coinsText.setString("Coins: " + std::to_string(coins));
	}


	void UpdateMenu(sf::RenderWindow& window, bool IsMouseClicked) {
		sf::Vector2i mousePosInt = sf::Mouse::getPosition(window);
		sf::Vector2f mousePosFloat = window.mapPixelToCoords(mousePosInt);
		sf::FloatRect buttonBounds = PlayButtonSprite.getGlobalBounds();
		
		//
		if (IsMouseClicked) {
			cout << "clicked"<<endl;
			if (buttonBounds.contains(mousePosFloat)) {
				//Player clicked on play button
				gameState = 2;
				countdownValue = 3;
				countdownClock.restart();
				SetPlayer();
				StartLevel();

			}
			else {
				for (int i = 0; i < total_skins; i++) {
					sf::FloatRect IconBounds = SkinIcons[i].getGlobalBounds();
					if (IconBounds.contains(mousePosFloat)) {
						int skinPrice = i * 100;
						if (unlockedSkins[i]) {
							current_chicken = i + 1;
							cout << "You pick skin " << chickenNames[i] << endl;
						}
						else if (coins >= skinPrice) {
							coins -= skinPrice;
							unlockedSkins[i] = true;
							current_chicken = i + 1;
							cout << "Skin " << chickenNames[i] << " purchased! " << endl;
							coinsText.setString("Coins: " + std::to_string(coins));
						}
						else {
							cout << "insufficient funds" << endl;
						}

						//current_chicken = i + 1;
						//cout << "Your Skin: "<< chickenNames[current_chicken-1] << endl;
						
						

						for (int k = 0; k < total_skins; k++) {
							if (!unlockedSkins[k]) {
								SkinIcons[k].setColor(sf::Color(255, 100, 100, 180));
							}
							else if (current_chicken == k + 1) {
								SkinIcons[k].setColor(sf::Color(255, 255, 255, 255));
							}
							else {
								SkinIcons[k].setColor(sf::Color(255, 255, 255, 100));
							}
						}
						break;
					}
				}

			}
			
			
		}
		if (buttonBounds.contains(mousePosFloat)) {
			PlayButtonSprite.setColor(sf::Color(0, 255, 0, 100));
		}
		else {
			PlayButtonSprite.setColor(sf::Color(0, 255, 0));
		}

	}


	void Update_Countdown() {
		if (countdownClock.getElapsedTime().asSeconds() >= 1.f) {
			countdownText.setScale(5,5);
			countdownValue--;
			countdownClock.restart();
			if (countdownValue <= 0) {
				gameState = 0;
			}
			//cout << countdownText.getScale().x << endl;
		}

		countdownText.setString(std::to_string(countdownValue));
		sf::FloatRect textBounds = countdownText.getLocalBounds();
		countdownText.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
		countdownText.setPosition(900.f / 2.f, 900.f / 2.f);
		//сделал красивое появление текста
		if (countdownText.getScale().x >= 1) {
			countdownText.setScale(countdownText.getScale().x - countdownClock.getElapsedTime().asSeconds() , countdownText.getScale().y - countdownClock.getElapsedTime().asSeconds());
		}
	}


	void Update(sf::RenderWindow& window, bool IsMouseClicked) {
		switch (gameState) {
		case 0:
			UpdateBackground();
			UpdatePlayer(window);
			UpdateGameTimer();
			UpdateBirds(1.f/60.f);
			CheckColissionWithBirds();
			break;
		case 1:

			UpdateMenu(window, IsMouseClicked);
			break;
		case 2:
			UpdateBackground();
			Update_Countdown();
			break;
		case 3:
		case 4:
			UpdateEndScreen();
			break;
		}

	}


	void Render(sf::RenderWindow& window) {
		switch (gameState) {
		case 0: //GAME

			window.clear(sf::Color(147, (static_cast <sf::Uint8>(193 - (Level * 2))), (static_cast <sf::Uint8>(255 - (Level * 2) )) ));
			for (int i = 0; i < bgClouds.size(); i++) {
				window.draw(bgClouds[i].sprite);
			}

			for (int i = 0; i < index_platform; i++) {
				platforms[i]->draw(window);
			}
			if (player != nullptr) { 
				player->draw(window);
				//player->DrawChickenHitbox(window);
			}		
			for (int i = 0; i < birds.size(); i++) {
				birds[i]->draw(window);
	/*			birds[i]->ShowBirdHitbox(window);*/
			}
			window.draw(coinsText);
			window.draw(GameCountdownText);
			break;
		case 1: //MENU
			window.clear(sf::Color::Cyan);
			window.draw(PlayButtonSprite);
			for (int i = 0; i < total_skins; i++) {
				window.draw(SkinIcons[i]);
				if (!unlockedSkins[i]) {
					int price = i * 100;
					priceText.setString(std::to_string(price));

				}
				else {
					priceText.setString("Unlocked");
					priceText.setFillColor(sf::Color(0, 255, 100, 100));


				}

				float iconX = SkinIcons[i].getPosition().x;
				//float iconY = SkinIcons[i].getPosition().y;
				sf::FloatRect textBounds = priceText.getLocalBounds();
				priceText.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
				priceText.setPosition(iconX + 50.f, 150.f);

				window.draw(priceText);

			}
			
			window.draw(coinsText);		


			break;
		case 2: //3, 2, 1!

			window.clear(sf::Color(147, (static_cast <sf::Uint8>(193 - (Level * 2))), (static_cast <sf::Uint8>(255 - (Level * 2)))));
			for (int i = 0; i < bgClouds.size() ; i++) {
				window.draw(bgClouds[i].sprite);
			}
			for (int i = 0; i < index_platform; i++) {
				platforms[i]->draw(window);
			}
			if (player != nullptr) player->draw(window);
			window.draw(countdownText);
			break;
		case 3:
			window.clear(sf::Color(50, 0, 0, 100));
			window.draw(GameEndText);
			window.draw(blinking_text);
			break;
		case 4:
			window.clear(sf::Color(0, 30, 0, 100));
			window.draw(GameEndText);
			window.draw(blinking_text);

			break;
		}

		
		window.display();
	}


	void DeletePlayer() {
		if (player != nullptr) {
			delete player;
		}
	}


	~Game() {
		if (player != nullptr) delete player;
		for (int i = 0; i < index_platform; i++) {
			delete platforms[i];

		}
		delete[] platforms;
		for (int i = 0; i < birds.size(); i++) {
			delete birds[i];
		}
		birds.clear();
		delete[] SkinIcons;
	}

};

int main() {
	srand(static_cast<unsigned int>(time(0)));

	int WindScaleX = 900;
	int WindScaleY = 900;
	sf::RenderWindow window(sf::VideoMode(WindScaleX, WindScaleY), "Chicken");
	window.setFramerateLimit(60);

	//--Choice-Chicken--//

	cout << "1. Basic Chicken" << endl;

	Game game;

	if (!game.SetPlatformImage()) return -1;
	if (!game.SetUiImage()) return -1;
	if (!game.SetFont()) return -1;
	//game.DoPlatform(1, 0.f, 700.f);
	//game.DoPlatform(1, 350.f, 500.f, 0.1f, 0.1f);
	//game.DoPlatform(1, 250.f, 350.f, 0.1f, 0.1f);
	//game.DoPlatform(1, 550.f, 250.f, 0.1f, 0.1f);
	//-----------------//
	bool IsMouseClicked = false;
	while (window.isOpen()) {
		sf::Event event;
		IsMouseClicked = false;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed) {
				window.close();
			}
			if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button ==  sf::Mouse::Button::Left) {
				IsMouseClicked = true;
			}

		}
		//other code
		game.Update(window, IsMouseClicked);
		
		game.Render(window);
	}

	return 0;
}





