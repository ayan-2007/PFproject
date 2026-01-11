#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

// g++ tumblepop.cpp -o tumblepop -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
using namespace sf;
using namespace std;
int screen_x = 1136;
int screen_y =896;




void initialize_enemies_for_level1(float enemy_x[], float enemy_y[], int enemy_direction[], int enemy_type[], 
                                   float enemy_speed_x[], float enemy_speed_y[], float enemy_x_before_teleport[], 
                                   float enemy_y_before_teleport[], Sprite enemySprites[],
                                   Texture &ghostRightTexture, Texture &ghostLeftTexture,
                                   Texture &skeletonRightTexture, Texture &skeletonLeftTexture,
                                   Texture &chelnovRightTexture, Texture &chelnovLeftTexture,
                                   Texture &invisibleRightTexture, Texture &invisibleLeftTexture,int layout);

void initialize_enemies_for_level2(float enemy_x[], float enemy_y[], int enemy_direction[], int enemy_type[], 
                                   float enemy_speed_x[], float enemy_speed_y[], 
                                   float enemy_x_before_teleport[], float enemy_y_before_teleport[],
                                   Sprite enemySprites[],  // ADDED
                                   Texture &ghostRightTexture, Texture &ghostLeftTexture,
                                   Texture &skeletonRightTexture, Texture &skeletonLeftTexture,
                                   Texture &chelnovRightTexture, Texture &chelnovLeftTexture,
                                   Texture &invisibleRightTexture, Texture &invisibleLeftTexture,int layout, bool enemy_captured[]);

void reinitializeEverythingForLevel2(float enemy_x[], float enemy_y[], int enemy_direction[], int enemy_type[], 
                                     float enemy_speed_x[], float enemy_speed_y[], float enemy_x_before_teleport[], 
                                     float enemy_y_before_teleport[], bool enemy_captured[], bool enemy_onGround[], 
                                     int type_enemy_captured[], int enemy_captured_stack[],
                                     float &player_x, float &player_y, int &player_direction, int &player_tries,
                                     bool powerUpSpawned[], float power_x[], float power_y[], int powerUpType[],
                                     int &vacuumScale, bool &gameover, bool &damageTaken, int &score, 
                                     bool &level1_completed, int &range, int &currentLevel,
                                     int &number_enemies_captured, int &enemy_stack_pointer, int &total_enemies_in_1,
                                     bool enemyIsShot[], float shotEnemy_x[], float shotEnemy_y[], 
                                     float shotEnemy_speed[], int shotEnemy_type[], bool &damagetaken,
                                     Sprite enemySprites[],  // ADD THIS
                                     Texture &ghostRightTexture, Texture &ghostLeftTexture,  // ADD THESE
                                     Texture &skeletonRightTexture, Texture &skeletonLeftTexture,
                                     Texture &chelnovRightTexture, Texture &chelnovLeftTexture,
                                     Texture &invisibleRightTexture, Texture &invisibleLeftTexture,int layout)
{

    damagetaken=false;
    
    for (int i = 0; i < 12; i++)
    {
        enemy_x[i] = 0;
        enemy_y[i] = 0;
        enemy_direction[i] = 0;
        enemy_type[i] = -1;
        enemy_speed_x[i] = 0;
        enemy_speed_y[i] = 0;
        enemy_x_before_teleport[i] = 0;
        enemy_y_before_teleport[i] = 0;
        enemy_captured[i] = false;
        enemy_onGround[i] = true; 
        type_enemy_captured[i] = -1;
        enemy_captured_stack[i] = -1; 
    }
    
   initialize_enemies_for_level2(enemy_x, enemy_y, enemy_direction, enemy_type, enemy_speed_x, enemy_speed_y, 
                              enemy_x_before_teleport, enemy_y_before_teleport, enemySprites, 
                              ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                              chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture, layout, enemy_captured);
    

    player_x = 576;
    player_y = 320;
    player_direction = -1;
    player_tries = 3;
    
    //reset everything pwoerup related
    for (int i = 0; i < 12; i++)
    {
        powerUpSpawned[i] = false;
        power_x[i] = 0;
        power_y[i] = 0;
        powerUpType[i] = rand() % 4; 
    }
    
   //reset everything enemy shot related
    for (int i = 0; i < 12; i++)
    {
        enemyIsShot[i] = false;
        shotEnemy_x[i] = 0;
        shotEnemy_y[i] = 0;
        shotEnemy_speed[i] = 0;
        shotEnemy_type[i] = 0;
    }
    
    
    vacuumScale = 3;
    gameover = false;
    damageTaken = false;
    level1_completed = true;
    range = 3;
    currentLevel = 2;
    number_enemies_captured = 0;
    enemy_stack_pointer = 0;
    total_enemies_in_1 = 12;
}

//function that runs every frame to animate eneimies
void shotEnemyCollision(int shotIndex, bool enemyIsShot[], float shotEnemy_x[], float shotEnemy_y[],   float enemy_x[], float enemy_y[], bool enemy_captured[],float enemy_x_before_teleport[], float enemy_y_before_teleport[])
{
    if (!enemyIsShot[shotIndex]) return;
    
    for (int enemyIndex = 0; enemyIndex < 12; enemyIndex++) {


        if (enemy_captured[enemyIndex]) continue;
        
        float range_x = 30.0f;
        float range_y = 30.0f;
        
        float distance_x = shotEnemy_x[shotIndex] - enemy_x[enemyIndex];
        float distance_y = shotEnemy_y[shotIndex] - enemy_y[enemyIndex];
        
        if (distance_x < 0) distance_x = -distance_x;
        if (distance_y < 0) distance_y = -distance_y;
        
        if ((distance_x <= range_x) && (distance_y <= range_y)) {
            enemy_x_before_teleport[enemyIndex] = enemy_x[enemyIndex];
            enemy_y_before_teleport[enemyIndex] = enemy_y[enemyIndex];
            enemy_x[enemyIndex] = 999;
            enemy_y[enemyIndex] = 999;
            enemy_captured[enemyIndex] = true;
            enemyIsShot[shotIndex] = false;
            break; //stop checking after first collision
        }
    }
}


void enemyAnimation(int index, RenderWindow &window, Sprite &enemySprite,int enemy_direction[], int previousEnemyDirection[], int currentEnemyFrame[],  int animationEnemyFrameCounter[], Texture &ghostRightTexture, Texture &ghostLeftTexture, Texture &skeletonRightTexture, Texture &skeletonLeftTexture, int enemy_type[],Texture &chelnovRightTexture,Texture &chelnovLeftTexture,Texture &invisibleRightTexture, Texture &invisibleLeftTexture)
{
    //setting the rect dimensions for the ghosts and skeletons
  int ghostRectRight[][4] = {{1158,8,48, 32}, {1108,8,48, 32}, {1058,8,48, 32}, {1008,8,48, 32}, {952,8,48, 32}, {902,8,48, 32}};
    int ghostRectLeft[][4] = {{8,8,48,32}, {58,8,48, 32}, {108,8,48, 32}, {158,8,48,32}, {214,8,48, 32}, {264,8,48,32}};
    int skeletonRectRight[][4] = {{980,34,48,38}, {930,34,48,38}, {880,34,48,38}, {830,34,48,38}};
    int skeletonRectLeft[][4] = {{330,34,48,38}, {380,34,48,38}, {430,34,48,38}, {480,34,48,38}};
    int chelnovRectRight[][4] = {{219,5,28,37},{188,6,24,36},{153,6,29,36},{124,5,23,37}};
    int chelnovRectLeft[][4] = {{41,5,28,37},{76,5,24,37},{106,6,29,36},{140,5,24,37}};
    int invisibleRectRight[][4] = {{902,18,32,38},{867,17,33,39},{832,18,32,38},{800,17,30,39}};
    int invisibleRectLeft[][4] = {{156,18,32,38},{194,17,33,39},{227,18,32,38},{262,17,30,39}};

    //when the direction changes the parameters that judge the animation change
    if (enemy_direction[index] != previousEnemyDirection[index])
    {
        //all are arrays because we have to simultaneously animate all 12 enemies
        currentEnemyFrame[index] = 0;
        animationEnemyFrameCounter[index] = 0;
        previousEnemyDirection[index] = enemy_direction[index];
    }

    //if the enemy is a ghost
    if (enemy_type[index] == 0)
    {
        animationEnemyFrameCounter[index]++;
        if (animationEnemyFrameCounter[index] >= 12)
        //controls the animation ^ (changes picture after), lower the faster animation
        {
            if (enemy_direction[index] == 1)
            {
                //if the ghost ism oving right
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) % 6;
                //gives an index between 0 and 5
                // 1 % 6 = 1 then 2 then 3 then 4 then 5 then 0 (6%6)

                //self explainatory
                int a = ghostRectRight[currentEnemyFrame[index]][0];
                int j = ghostRectRight[currentEnemyFrame[index]][1];
                int k = ghostRectRight[currentEnemyFrame[index]][2];
                int z = ghostRectRight[currentEnemyFrame[index]][3];
                enemySprite.setTexture(ghostRightTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            else if (enemy_direction[index] == -1)//if the ghost is moving left
            {
                //doing the samething for it as right
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) % 6;
                int a = ghostRectLeft[currentEnemyFrame[index]][0];
                int j = ghostRectLeft[currentEnemyFrame[index]][1];
                int k = ghostRectLeft[currentEnemyFrame[index]][2];
                int z = ghostRectLeft[currentEnemyFrame[index]][3];
                enemySprite.setTexture(ghostLeftTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            animationEnemyFrameCounter[index] = 0;
        }
    }
    //if the neemy is a skeleton
    else if (enemy_type[index] == 1)
    {
        //doing everything all over again for both skeleton right and left, that i did for ghost
        animationEnemyFrameCounter[index]++;

        if (animationEnemyFrameCounter[index] >= 12)
        {
            if (enemy_direction[index] == 1)
            {
                //Moving right - skeleton
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = skeletonRectRight[currentEnemyFrame[index]][0];
                int j = skeletonRectRight[currentEnemyFrame[index]][1];
                int k = skeletonRectRight[currentEnemyFrame[index]][2];
                int z = skeletonRectRight[currentEnemyFrame[index]][3];
                enemySprite.setTexture(skeletonRightTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            else if (enemy_direction[index] == -1)//skeleton moving left
            {
           
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = skeletonRectLeft[currentEnemyFrame[index]][0];
                int j = skeletonRectLeft[currentEnemyFrame[index]][1];
                int k = skeletonRectLeft[currentEnemyFrame[index]][2];
                int z = skeletonRectLeft[currentEnemyFrame[index]][3];
                enemySprite.setTexture(skeletonLeftTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            animationEnemyFrameCounter[index] = 0;
        }
    }
    else if (enemy_type[index] == 2)
    {
        //doing everything all over again for both skeleton right and left, that i did for ghost
        animationEnemyFrameCounter[index]++;

        if (animationEnemyFrameCounter[index] >= 12)
        {
            if (enemy_direction[index] == 1)
            {
                //Moving right chelnov
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = chelnovRectRight[currentEnemyFrame[index]][0];
                int j = chelnovRectRight[currentEnemyFrame[index]][1];
                int k = chelnovRectRight[currentEnemyFrame[index]][2];
                int z = chelnovRectRight[currentEnemyFrame[index]][3];
                enemySprite.setTexture(chelnovRightTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            else if (enemy_direction[index] == -1)//chelnov moving left
            {
           
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = chelnovRectLeft[currentEnemyFrame[index]][0];
                int j = chelnovRectLeft[currentEnemyFrame[index]][1];
                int k = chelnovRectLeft[currentEnemyFrame[index]][2];
                int z = chelnovRectLeft[currentEnemyFrame[index]][3];
                enemySprite.setTexture(chelnovLeftTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            animationEnemyFrameCounter[index] = 0;
        }
    }
    else if (enemy_type[index] == 3)
    {
        animationEnemyFrameCounter[index]++;

        if (animationEnemyFrameCounter[index] >= 12)
        {
            if (enemy_direction[index] == 1)
            {
                //Moving right invisible
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = invisibleRectRight[currentEnemyFrame[index]][0];
                int j = invisibleRectRight[currentEnemyFrame[index]][1];
                int k = invisibleRectRight[currentEnemyFrame[index]][2];
                int z = invisibleRectRight[currentEnemyFrame[index]][3];
                enemySprite.setTexture(invisibleRightTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            else if (enemy_direction[index] == -1)//inbisible moving left
            {
           
                currentEnemyFrame[index] = (currentEnemyFrame[index] + 1) %4;
                int a = invisibleRectLeft[currentEnemyFrame[index]][0];
                int j = invisibleRectLeft[currentEnemyFrame[index]][1];
                int k = invisibleRectLeft[currentEnemyFrame[index]][2];
                int z = invisibleRectLeft[currentEnemyFrame[index]][3];
                enemySprite.setTexture(invisibleLeftTexture);
                enemySprite.setTextureRect(IntRect(a, j, k, z));
            }
            animationEnemyFrameCounter[index] = 0;
        }
    }
}

// Function to award time-based completion bonuses
void timeScoreboard(int &score, int timer, int currentLevel, bool &timeBonusAwarded)
{
    //if true then already award so dont reaward it
    if (timeBonusAwarded) return;
    
    if (currentLevel == 1)
    {
        //level 1 time bonuses: <60s = 500, <45s = 1000, <30s = 2000
        if (timer < 30)
        {
            score += 2000;
        }
        else if (timer < 45)
        {
            score += 1000;
        }
        else if (timer < 60)
        {
            score += 500;
        }
        timeBonusAwarded = true;
    }
    else if (currentLevel == 2)
    {
        //level 2 time bonuses: <120s = 750, <90s = 1500, <60s = 3000
        if (timer < 60)
        {
            score += 3000;
        }
        else if (timer < 90)
        {
            score += 1500;
        }
        else if (timer < 120)
        {
            score += 750;
        }
        timeBonusAwarded = true;
    }
}

void checklevelstate(bool enemy_captured[], bool &level1_complete,int &currentLevel,float &player_x, float &player_y,int &score,bool damageTaken,int timer, bool &level1TimeBonusAwarded)
{
    int captured_count = 0;
    for (int i = 0; i < 12; i++)
    {
        if (enemy_captured[i])
            captured_count++;
    }
   
    if (captured_count == 12 && currentLevel == 1)
    {  
        level1_complete = true;
        // Award time bonus for level 1 completion
        timeScoreboard(score, timer, 1, level1TimeBonusAwarded);
        currentLevel = 2;
    }  
    else
        level1_complete = false;
}

//function that runs when the player dies (tries = 0)
void gameover_screen(RenderWindow &window, bool gameover)
{
    //boolean that is false, becomes true when player_tries == 0
    if (!gameover)
        return;
   
    //load textures once
    Texture gameOverTex;

    Sprite gameOver;
    gameOver.setTexture(gameOverTex);
    gameOver.setScale(0.9, 0.9);
    gameOver.setPosition(160, 0);

    Texture gameOverplayer;

    Sprite gameOverplayerSprite;
    gameOverplayerSprite.setTexture(gameOverplayer);
    gameOverplayerSprite.setScale(8,8);
    gameOverplayerSprite.setPosition(450, 500);

    // game over screen
    while (window.isOpen())
    {
        Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
            {
                window.close();
                return;
            }
            if (ev.type == Event::KeyPressed)
            {
                if (ev.key.code == Keyboard::Escape)
                {
                    window.close();
                    return;
                }
            }
        }

        window.clear();
        window.draw(gameOver);
        window.draw(gameOverplayerSprite);
        window.display();
    }
} //end of function

//function that handles the vacuum effect
void vacuumEffect(Sprite &PlayerSprite, int player_direction, Texture &vacuumTextureLeft, Texture &vacuumTextureRight, Sprite &vacuumSpriteLeft, Sprite &vacuumSpriteRight, float &player_x, float &player_y, RenderWindow &window, int &vacuumScale)
{
    //if the player is looking right and presses the right key
    if (player_direction == 1 && Keyboard::isKeyPressed(Keyboard::Right))
    {
        //then draw the vacuum at the player's coordinates
        vacuumSpriteRight.setTexture(vacuumTextureRight);
        vacuumSpriteRight.setTextureRect(IntRect(755, 172,48, 32));
        vacuumSpriteRight.setPosition(player_x + 96, (player_y + 24));
        vacuumSpriteRight.setScale(vacuumScale, 3);
        window.draw(vacuumSpriteRight);
    }
    else if (player_direction == -1 && Keyboard::isKeyPressed(Keyboard::Left))
    {
        //do the same thing for left
        vacuumSpriteLeft.setTexture(vacuumTextureLeft);
        vacuumSpriteLeft.setTextureRect(IntRect(349, 172,48, 32));
        vacuumSpriteLeft.setPosition(player_x - (2 * 96), (player_y + 24));
        vacuumSpriteLeft.setScale(vacuumScale, 3);
        window.draw(vacuumSpriteLeft);
    }
}

//function that handles score called when an enemy is captured
void scoring_system(int enemy_index, int enemy_type[], int &score, bool damageTaken, bool level1_completed)
{
    // Award points based on enemy type when captured
    if (enemy_type[enemy_index] == 0)
    { // ghost
        score += 50;
    }
    else if (enemy_type[enemy_index] == 1)
    { // skeleton
        score += 75;
    }
    else if (enemy_type[enemy_index] == 3)
    { // for invisible man
        score += 200;
    }
    else if (enemy_type[enemy_index] == 2)
    { // for chelnov
        score += 150;
    }

}
void displaytimer(RenderWindow &window, int &timer,int &frameCounter)
{
    Font font;
    font.loadFromFile("Data/Assets/smalle.ttf");
    Text timerText;
    timerText.setFont(font);
    timerText.setString("TIME: ");
    timerText.setFillColor(Color::Black);
    timerText.setCharacterSize(30);
    timerText.setPosition(70, 100);
    window.draw(timerText);


    frameCounter++;
    if (frameCounter >= 60)
    {
        timer++;
        frameCounter = 0;
    }

    Text timerValue;
    timerValue.setFont(font);
    timerValue.setString(to_string(timer));
    timerValue.setCharacterSize(30);
    timerValue.setFillColor(Color::Red);
    timerValue.setPosition(180, 100);
    window.draw(timerValue);
}
void displaylifes(RenderWindow &window, int &player_tries)
{
    Font font;
    font.loadFromFile("Data/Assets/smalle.ttf");
    Text lifeText;
    lifeText.setFont(font);
    lifeText.setString("LIVES: ");
    lifeText.setFillColor(Color::Red);
    lifeText.setCharacterSize(30);
    lifeText.setPosition(70, 132);
    window.draw(lifeText);

    Text lifeValue;
    lifeValue.setFont(font);
    lifeValue.setString(to_string(player_tries));
    lifeValue.setCharacterSize(30);
    lifeValue.setFillColor(Color::Green);
    lifeValue.setPosition(180, 132);
    window.draw(lifeValue);
}   
//function that displays score
void displayscore(RenderWindow &window, int &score)
{
    Font font;
    font.loadFromFile("Data/Assets/smalle.ttf");
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("SCORE: ");
    scoreText.setFillColor(Color::Red);
    scoreText.setCharacterSize(30);
    scoreText.setPosition(70, 65);
    window.draw(scoreText);

    Text scoreValue;
    scoreValue.setFont(font);
    scoreValue.setString(to_string(score));
    scoreValue.setCharacterSize(30);
    scoreValue.setFillColor(Color::Yellow);
    scoreValue.setPosition(180, 65);
    window.draw(scoreValue);
}
void drawShotEnemies(RenderWindow &window, bool enemyIsShot[], float shotEnemy_x[], float shotEnemy_y[],
                    int shotEnemy_type[], Sprite &ghostShootSpriteRight, Sprite &skeletonShootSpriteRight,Sprite &chelnovShootSpriteRight,
                Sprite &invisibleShootSpriteRight)
{
    for (int i = 0; i < 12; i++) {
        if (!enemyIsShot[i]) continue;
       
        if (shotEnemy_type[i] == 0) { //Ghost
            ghostShootSpriteRight.setPosition(shotEnemy_x[i], shotEnemy_y[i]);
            window.draw(ghostShootSpriteRight);
        } 
        else if(shotEnemy_type[i] == 1)
         { //Skeleton
            skeletonShootSpriteRight.setPosition(shotEnemy_x[i], shotEnemy_y[i]);
            window.draw(skeletonShootSpriteRight);
        }
        else if(shotEnemy_type[i] == 2){//chelnov
            chelnovShootSpriteRight.setPosition(shotEnemy_x[i],shotEnemy_y[i]);
            window.draw(chelnovShootSpriteRight);
        }
        else if(shotEnemy_type[i] == 3){//invisible
            invisibleShootSpriteRight.setPosition(shotEnemy_x[i],shotEnemy_y[i]);
            window.draw(invisibleShootSpriteRight);
        }
    }
}

void updateShotEnemies(bool enemyIsShot[], float shotEnemy_x[], float shotEnemy_y[], float shotEnemy_speed[])
{
    for (int i = 0; i < 12; i++) {
        if (!enemyIsShot[i]) continue;
       

        shotEnemy_x[i] += shotEnemy_speed[i];
       
       
        if (shotEnemy_x[i] < -100 || shotEnemy_x[i] > 1200) {
            enemyIsShot[i] = false;
        }
    }
}
//function that handles all the shooting related stuff from the stack that has enemies sucked in
void shootEnemy(int enemy_captured_stack[], int &enemy_stack_pointer, int player_direction,
                float player_x, float player_y, int type_enemy_captured[],
                bool enemyIsShot[], float shotEnemy_x[], float shotEnemy_y[],
                float shotEnemy_speed[], int shotEnemy_type[], float shootSpeed)
{
    if (enemy_stack_pointer == 0) return; //Stack empty
   
    // Find the last captured enemy
    int enemyIndex = -1;
    for (int i = 11; i >= 0; i--) {
        if (enemy_captured_stack[i] != -1) {
            enemyIndex = i;
            break;
        }
    }
   
    if (enemyIndex == -1) return;
   
    //find free slot for shot enemy
    int shotIndex = -1;
    for (int i = 0; i < 12; i++) {
        if (!enemyIsShot[i]) {
            shotIndex = i;
            break;
        }
    }
   
    if (shotIndex == -1) return;
   
    //set the initial values
    enemyIsShot[shotIndex] = true;
    shotEnemy_x[shotIndex] = player_x;
    shotEnemy_y[shotIndex] = player_y;
    shotEnemy_type[shotIndex] = type_enemy_captured[enemyIndex];
   
    if (player_direction == 1) { //if plyer is looking right
        shotEnemy_speed[shotIndex] = shootSpeed;
    } else { //left
        shotEnemy_speed[shotIndex] = -shootSpeed;
    }
   
    //remove from captured stack
    enemy_captured_stack[enemyIndex] = -1;
    enemy_stack_pointer--;
}

//function that handles all the factors that change due to power ups
void powerUpEffect(int index, float power_x[], float power_y[], int powerUpType[], float player_x, float player_y, int &range, int &player_tries, float &speed, Sprite powerSprite[], int &vacuumScale){
    if (power_x[index] == 999 && power_y[index] == 999) return;
    //if the power up has already collided with the player then dont need to check it

    float collision_range_x = 30.0f;
    float collision_range_y = 30.0f;
    // range b/w the the player n power up where i detect a collision

    float distance_x = power_x[index] - player_x; // calculating the distance b/w player n powerup
    float distance_y = power_y[index] - player_y;

    //if they go into negative then make them positive
    if (distance_x < 0) distance_x *= -1;
    if (distance_y < 0) distance_y *= -1;

    if ((distance_x < collision_range_x) && (distance_y < collision_range_y))
    { //if they colliding then
        if (powerUpType[index] == 0)
        { // 0 speed 1 pistol 2 pow 3 life
            speed += 1;
            power_x[index] = 999;
            power_y[index] = 999;
              //setting the coordinates of the power up to a high number that cant
            //be reached so there are no infinite collisions
            powerSprite[index].setPosition(power_x[index], power_y[index]);
            return;
        }
        else if (powerUpType[index] == 1)
        {//doing the same for pistol
            power_x[index] = 999;
            power_y[index] = 999;
            powerSprite[index].setPosition(power_x[index], power_y[index]);
            return;
        }
        else if (powerUpType[index] == 2)
        {//and for pow
            range += 1;
            power_x[index] = 999;
            power_y[index] = 999;
            powerSprite[index].setPosition(power_x[index], power_y[index]);
            vacuumScale += 1;
        }
        else if (powerUpType[index] == 3)
        {//and for life
            player_tries += 1;
            power_x[index] = 999;
            power_y[index] = 999;
            powerSprite[index].setPosition(power_x[index], power_y[index]);
        }
    }
}

//function that handles the drawing of the powerups at positions where enemies died
void powerUps(int powerUpType[], bool powerUpSpawned[], float power_x[], float power_y[], RenderWindow &window, Texture &powerTexture, int index, float enemy_x_before_teleport[], float enemy_y_before_teleport[], bool enemy_captured[], float enemy_speed_x[], float enemy_speed_y[], Sprite powerSprite[])
{

    if (powerUpSpawned[index] && (power_x[index] == 999 && power_y[index] == 999))
    {
        return;
    } //if the power up has already spawned and collidied with then dont redraw it

    if (enemy_captured[index])
    { //when the current enemy gets captured place a powerup on its x and y coords
        int currentPowerUp = powerUpType[index];
        if (currentPowerUp == 0)
        { //for speed NEED FOR SPEED UNDERGROUND 2 JUST GOATED BTW FYI

            //seeting the textures and the rects
            powerSprite[index].setTexture(powerTexture);
            powerSprite[index].setTextureRect(IntRect(82, 393, 16, 16));
            enemy_speed_x[index] = 0;//probably extremely unneeded lekin idk mental satisfaction
            enemy_speed_y[index] = 0;
            //setting the powerup sprite's position
            powerSprite[index].setPosition(enemy_x_before_teleport[index], enemy_y_before_teleport[index] + 75);//+75 just trial and error
            powerSprite[index].setScale(3, 2);
            power_x[index] = enemy_x_before_teleport[index];
            power_y[index] = enemy_y_before_teleport[index];
            window.draw(powerSprite[index]);
        }
        else if (currentPowerUp == 1)
        { //everything same for pistol
            powerSprite[index].setTexture(powerTexture);
            powerSprite[index].setTextureRect(IntRect(434, 386, 32, 21));
            enemy_speed_x[index] = 0;
            enemy_speed_y[index] = 0;
            powerSprite[index].setPosition(enemy_x_before_teleport[index], enemy_y_before_teleport[index] +40);
            powerSprite[index].setScale(3, 2);
            power_x[index] = enemy_x_before_teleport[index];
            power_y[index] = enemy_y_before_teleport[index];
            window.draw(powerSprite[index]);
        }
        else if (currentPowerUp == 2)
        { //and for pow
            powerSprite[index].setTexture(powerTexture);
            powerSprite[index].setTextureRect(IntRect(217, 387, 32, 19));
            enemy_speed_x[index] = 0;
            enemy_speed_y[index] = 0;
            powerSprite[index].setPosition(enemy_x_before_teleport[index], enemy_y_before_teleport[index] + 75);
            powerSprite[index].setScale(3, 2);
            power_x[index] = enemy_x_before_teleport[index];
            power_y[index] = enemy_y_before_teleport[index];
            window.draw(powerSprite[index]);
        }
        else if (currentPowerUp == 3)
        { //and for life
            powerSprite[index].setTexture(powerTexture);
            powerSprite[index].setTextureRect(IntRect(519, 389, 16, 16));
            enemy_speed_x[index] = 0;
            enemy_speed_y[index] = 0;
            powerSprite[index].setPosition(enemy_x_before_teleport[index], enemy_y_before_teleport[index] + 75);
            powerSprite[index].setScale(3, 2);
            power_x[index] = enemy_x_before_teleport[index];
            power_y[index] = enemy_y_before_teleport[index];
            window.draw(powerSprite[index]);
        }
        powerUpSpawned[index] = true;
        //the power up flag is set to true to make sure they dont respawn
    }
}


void dyingAnimation(bool &greenSelected,Sprite &PlayerSprite, Texture &PlayerTexture, int &currentDyingFrame, int &dyingFrameCounter){
    int a,j,k,z;
    int dyingSpritesYellow[][6] = {{1100,273,32,45},{1051,274,34,43},{1002,274,32,42},{953,274,35,37},{904,274,30,33},{810,274,23,16}};
    int dyingSpritesGreen[][6] = {{1100,85,32,45},{1051,85,33,43},{1002,85,32,42},{953,85,35,37},{904,85,30,33},{810,85,23,16}};
    
    dyingFrameCounter++;
    if(dyingFrameCounter >= 10){ 
        currentDyingFrame = (currentDyingFrame + 1) % 6;
        dyingFrameCounter = 0;
    }
    
    if(greenSelected){
        a = dyingSpritesGreen[currentDyingFrame][0];
        j = dyingSpritesGreen[currentDyingFrame][1];
        k = dyingSpritesGreen[currentDyingFrame][2];
        z = dyingSpritesGreen[currentDyingFrame][3];
    }
    else{
        a = dyingSpritesYellow[currentDyingFrame][0];
        j = dyingSpritesYellow[currentDyingFrame][1];
        k = dyingSpritesYellow[currentDyingFrame][2];
        z = dyingSpritesYellow[currentDyingFrame][3];
    }
    PlayerSprite.setTexture(PlayerTexture);
    PlayerSprite.setTextureRect(IntRect(a,j,k,z));
    PlayerSprite.setScale(3,3);
}

//this function handles all the player related animations
void playerAnimate(int &currentFrame, int &animationFrameCounter, Sprite &PlayerSprite, Texture &PlayerTexture, int &player_direction, bool movingRight, bool movingLeft, int &previousDirection, Texture &playerRightTexture, Texture &playerLeftTexture,bool &greenSelected,bool &yellowSelected)
{
    int a,j,k,z;
    int rightSprites[4][4] = {{900,42, 32,37}, {867,42,32,37},  {834,42, 32,37}, {801,42,32,37}};//green
    // all the coordinates for int rect for the right animation
    int leftSprites[4][4] = {{220,42, 32, 37},  {253,42, 32, 37},{286,42, 32, 37}, {319,42, 32, 37}};
// same thing for left for green

       int rightSpritesYellow[4][4] = {{900,231,32,39},{867,231,32,39},{834,231,32,39},{801,231,32,39}};
    int leftSpritesYellow[4][4] = {{220,231,32,39},{253,231,32,39},{286,231,32,39},{319,231,32,39}};

    //reset the animating variables when the character changes directions
    if (player_direction != previousDirection)
    {
        currentFrame = 0;
        animationFrameCounter = 0;
        previousDirection = player_direction;

        //when not moving, just spawned in setting its idle state sprie
        if (player_direction == 1)
        {
            PlayerSprite.setTexture(playerRightTexture);
            if(greenSelected){
            PlayerSprite.setTextureRect(IntRect(1104,42, 32, 37));
            }
            else{
                PlayerSprite.setTextureRect(IntRect(1104,231,32,39));
            }
        }
        else
        {
            PlayerSprite.setTexture(playerLeftTexture);
           if(greenSelected){
            PlayerSprite.setTextureRect(IntRect(16,42, 32, 37));
            }
            else{
                PlayerSprite.setTextureRect(IntRect(16,231,32,39));
            }
        }
        return;//when the player is not moving dont run the following code for animation cuz not needed
    }

 
    if (!movingLeft && !movingRight)
    //this is when the player WAS moving then stopped moving
    {
        if (player_direction == 1)
        {
           PlayerSprite.setTexture(playerRightTexture);
            if(greenSelected){
            PlayerSprite.setTextureRect(IntRect(1104,42, 32, 37));
            }
            else{
                PlayerSprite.setTextureRect(IntRect(1104,231,32,39));
            }
        }
        else
        {
             PlayerSprite.setTexture(playerLeftTexture);
           if(greenSelected){
            PlayerSprite.setTextureRect(IntRect(16,42, 32, 37));

            }
            else{
                PlayerSprite.setTextureRect(IntRect(16,231,32,39));
            }
        }
        currentFrame = 0;
        animationFrameCounter = 0;
        return; //when not moving so we dont need to run the animation part of the function
        // so ending the  function here
    }
    //moving right
    if (player_direction == 1 && movingRight)
    {
        animationFrameCounter++;
        if (animationFrameCounter >= 6)
        { //cotrols how fast the animation is, lesser number after >= faster the animation
            currentFrame = (currentFrame + 1) %4;//gives a value b/w 0 and 3 (4 indexes)
            //1%4 = 1 then 2 then 3 then 0 (4%4)
            // setting the int rect values from the arr
            if(greenSelected){
             a = rightSprites[currentFrame][0];
             j = rightSprites[currentFrame][1];
             k = rightSprites[currentFrame][2];
             z = rightSprites[currentFrame][3];
            }
            else{
             a = rightSpritesYellow[currentFrame][0];
             j = rightSpritesYellow[currentFrame][1];
             k = rightSpritesYellow[currentFrame][2];
             z = rightSpritesYellow[currentFrame][3];
            }
            PlayerSprite.setTexture(playerRightTexture);
            PlayerSprite.setTextureRect(IntRect(a, j, k, z));
            PlayerSprite.setScale(3,3);
            animationFrameCounter = 0;

        }
    }
    // doing the same thing for left side
    else if (player_direction == -1 && movingLeft)
    {
        animationFrameCounter++;

        if (animationFrameCounter >= 6)
        {
            currentFrame = (currentFrame + 1) %4;
            // cycles through the sprites array from index 0 to 3, and resets
            if(greenSelected){
             a = leftSprites[currentFrame][0];
             j = leftSprites[currentFrame][1];
             k = leftSprites[currentFrame][2];
             z = leftSprites[currentFrame][3];
            }
            else{
             a = leftSpritesYellow[currentFrame][0];
             j = leftSpritesYellow[currentFrame][1];
             k = leftSpritesYellow[currentFrame][2];
             z = leftSpritesYellow[currentFrame][3];
            }
            PlayerSprite.setTexture(playerLeftTexture);
            PlayerSprite.setTextureRect(IntRect(a, j, k, z));
            animationFrameCounter = 0;
        }
    }
}

//this function handles everything related to when the player collidies with the enemy
//player will lose a try and also his run wont be damageless, setting that flag for scoring purposes
void playerEnemyCollision(RenderWindow &window, int &player_tries, float &player_x, float &player_y, int index, float enemy_x[], float enemy_y[], Sprite &PlayerSprite, bool enemy_captured[], bool &damageTaken, bool &gameover,bool greenSelected, Texture &PlayerTexture, bool &isDying)
{
    if (enemy_captured[index])
        return;//if enemy is captured we dont need to calculate it's collision

    if (player_tries < 0)
    {
        player_tries = 0;//clamping the player lives for prevention reasons
    }

    //setting a range in x and y directions below which i wil detect the collision
    float collision_range_x = 35.0f;
    float collision_range_y = 35.0f;

    float distance_x = enemy_x[index] - player_x;
    float distance_y = enemy_y[index] - player_y;
    //finding the distance between the player and the enemy
    if (distance_x < 0)
        distance_x *= -1;
    if (distance_y < 0)
        distance_y *= -1;

    if (player_tries == 0)
    {
        
        gameover = true;//setting this true for the gameover function to takeover
    }

    if ((distance_x < collision_range_x) && (distance_y < collision_range_y))
    //if the distance b/w player and enemy is within the range then there is a collision detected
    {
        // Only trigger death if not already dying
        if (!isDying) {
            isDying = true; // Start dying animation
            damageTaken = true;//for score
            player_tries -= 1;
        }
    }

    if (!isDying) {
        PlayerSprite.setPosition(player_x, player_y);
    }
}
void display_level_2(RenderWindow &window, char **lvl, Texture &bgTex, Sprite &bgSprite, Texture &blockTexture, Sprite &blockSprite, const int height, const int width, const int cell_size,bool level1_completed,int layout, Texture &bgLevel2,Texture &blockLevel2 )
{    //first clear the entire level array
    bgSprite.setTexture(bgLevel2);
    bgSprite.setScale((float)screen_y / bgLevel2.getSize().y* 1.2f, (float)screen_y / bgLevel2.getSize().y);
    blockSprite.setTexture(blockLevel2);
    blockSprite.setTextureRect(IntRect(1354,74,64,64));
    for (int i=0;i<height;i++) {
        for (int j=0;j<width;j++) {
            lvl[i][j]= ' ';
        }
    }
    //always set up level 2 when this function is called
    for (int j = 0; j < width; j++)
    {
        lvl[0][j] = '#';
    }
    for (int j = 0; j < width; j++)
    {
        lvl[13][j] = '#';
    }
    for (int j = 0; j < height; j++)
    {
        lvl[j][0] = '#';
    }
    for (int j = 0; j < height; j++)
    {
        lvl[j][17] = '#';
    }
    //this would be random

   switch(layout)
   {
    case 0:{
     for(int j=1;j<=2;j++){
        lvl[3][j]='#';
    }
     for(int j=1;j<=2;j++){
        lvl[6][j]='#';
    }
     for(int j=1;j<4;j++){
        lvl[9][j]='#';
     }
    for(int j=1;j<7;j++){
        lvl[12][j]='#';
}
for(int i=3;i<=10;i++){
    for(int j=2;j<=9;j++){
    if(i==j)
    lvl[i][j]='#';}
}
 for(int j=13;j<17;j++){
        lvl[3][j]='#';
    }
     for(int j=14;j<17;j++){
        lvl[6][j]='#';
    }
     for(int j=13;j<17;j++){
        lvl[9][j]='#';
     }
      for(int j=8;j<11;j++){
        lvl[3][j]='#';
     }
    }break;
    case 1:{
             for(int j=1;j<3;j++){
        lvl[3][j]='#';
    }
     for(int j=1;j<=3;j++){
        lvl[6][j]='#';
    }
     for(int j=1;j<4;j++){
        lvl[9][j]='#';
     }
    for(int j=1;j<7;j++){
        lvl[12][j]='#';
}
for(int i=3;i<height-1;i++){
    for(int j=2;j<=12;j++){
    if(i==j)
    lvl[i][j]='#';}
}
 for(int j=16;j<17;j++){
        lvl[3][j]='#';
    }
     for(int j=13;j<17;j++){
        lvl[6][j]='#';
    }
     for(int j=14;j<17;j++){
        lvl[9][j]='#';
     }
      for(int j=8;j<11;j++){
        lvl[3][j]='#';
     }
    break;
}
    case 2:{
        for(int j=1;j<5;j++){
            lvl[3][j]='#';
        }
        for(int j=9;j<13;j++){
            lvl[4][j]='#';
        }
        for(int i=4;i<11;i++){
             for(int j=2;j<=9;j++){
                 if(i==j)
                    lvl[i][j]='#';
        }   }
        for(int j=10;j<14;j++){
            lvl[10][j]='#';
        }
        for(int j=1;j<5;j++){
            lvl[9][j]='#';
}
for (int j=14;j<17;j++){
        lvl[7][j]='#';
    }

    }break;
    case 3:{
        for(int j=1;j<4;j++){
                lvl[3][j]='#';
            }
            for(int i=4;i<11;i++){
                for(int j=4;j<=10;j++){
                    if(i==j)
                        lvl[i][j]='#';
            }   }
            for(int j=1;j<5;j++){
                lvl[9][j]='#';
            }
            for(int j=9;j<12;j++){
                lvl[9][j]='#';
            }
            for(int j=10;j<12;j++){
                lvl[5][j]='#';
            }
            for(int j=14;j<17;j++){
                lvl[3][j]='#';}
              for(int j=15;j<17;j++){
                lvl[6][j]='#';}
               for(int j=14;j<17;j++){
                lvl[10][j]='#';}    
    }break;

    }
    window.draw(bgSprite);

    for (int i = 0; i < height; i += 1)
    {
        for (int j = 0; j < width; j += 1)
        {
            if (lvl[i][j] == '#')
            {
                blockSprite.setPosition(j * cell_size, i * cell_size);
                window.draw(blockSprite);
            }
            else if(lvl[i][j]=='\\')
            {
                    blockSprite.setTextureRect(IntRect(353,688,64,64));//this shitr random set krr iskooo
                     blockSprite.setPosition(j * cell_size, i * cell_size);
                    window.draw(blockSprite);
            }
        }
    }
}
void ignoreblock(char **lvl, float &player_x, float &player_y, const int cell_size, int &Pheight, int &Pwidth, const int height, bool &ignorePlatforms, bool &onGround)
{ //this functions makes player move downward ignoring the block below
    //oly allow dropping through if player is on ground
    //fix this for last row
    if (!onGround)
        return;
    int player_row = (player_y+Pheight)/cell_size;
    if(player_row>=height-1)//if player tries going below the bottom row return
    return;
   
    //ignoring platforms now
    ignorePlatforms = true;
    //moving character a lil down to start falling through
    // gravity will take over and player will fall
    player_y += 5.0f; // move it down by 5 pixels to make playeer  fall
    //onGround to false so gravity applies
    onGround = false;
}
//this function controls everything related to sucking enemy in the vacuum stuff
void suckEnemy(char **lvl, int index, float enemy_x[], float enemy_y[], float player_x, float player_y, int &player_direction, const int cell_size, int enemyHeight, int &number_enemies_captured, int type_enemy_captured[], int enemy_type[], bool enemy_captured[], int enemy_captured_stack[], int &enemy_stack_pointer, int &total_enemies_in_1, int &range, float enemy_x_before_teleport[], float enemy_y_before_teleport[], Sprite &PlayerSprite, Texture &vacuumTextureLeft, Texture &vacuumTextureRight, Sprite &vacuumSpriteLeft, Sprite &vacuumSpriteRight, RenderWindow &window, int &vacuumScale, int &score, bool &damageTaken, bool &level1_completed)
{
    if (enemy_captured[index])
        return; //if the enemy is already captured no need to check anything
    if (number_enemies_captured == 3 && (!level1_completed))
    {
        return; //cannot capture enemy if the stuff is full cuz u can only have 3 enemies captured at once in lvl 1
    }
    else if(level1_completed && number_enemies_captured == 5){
        return;
    }

    //again mapping pixel cooedinates into indexes for both the player and enemies
    int player_row = static_cast<int>((player_y + (enemyHeight / 2))) / cell_size; // center-ish row
    int player_col = static_cast<int>(player_x) / cell_size;                       //left edge column

    int enemy_row = static_cast<int>((enemy_y[index] + (enemyHeight / 2))) / cell_size;
    int enemy_col = static_cast<int>(enemy_x[index]) / cell_size;

    //if the enemy on the current index is not on the same vertical level then skip it
    if (player_row != enemy_row)
        return;
    if (player_direction == 1 && Keyboard::isKeyPressed(Keyboard::Right))
    { //if facing right
        if (enemy_col >= player_col && enemy_col <= player_col + range)
        //if the player is moving right and the enemy's column is within range;
        //eg enemy_col = 8,player_col = 7, 7>8 AND 8<7+range(which is 3 at default) sooo its in range
        //so suck it
        {
            //vacuum "animation lmao"
            vacuumEffect(PlayerSprite, player_direction, vacuumTextureLeft, vacuumTextureRight, vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window, vacuumScale);

            //make the necessary changes in arrays n indexes n stack n positions blah blah
            enemy_captured[index] = true;
            type_enemy_captured[enemy_stack_pointer] = enemy_type[index];  // Store type FIRST
            enemy_captured_stack[enemy_stack_pointer] = enemy_type[index]; // Then store in stack
            enemy_stack_pointer += 1;  // THEN increment pointer

            //probably should remove these variables idk why i got so many of these breh
            number_enemies_captured += 1;
            total_enemies_in_1 -= 1;
            enemy_x_before_teleport[index] = enemy_x[index];
            enemy_y_before_teleport[index] = enemy_y[index];
            enemy_x[index] = 999;
            enemy_y[index] = 999;
            // Update score when enemy is captured
            scoring_system(index, enemy_type, score, damageTaken, level1_completed);
        }

        //same for left side
    }
    else if (player_direction == -1 && Keyboard::isKeyPressed(Keyboard::Left))
    { //if facing left
        if (enemy_col <= player_col && enemy_col >= player_col - range)
        {
            vacuumEffect(PlayerSprite, player_direction, vacuumTextureLeft, vacuumTextureRight, vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window, vacuumScale);
            enemy_captured[index] = true;
            type_enemy_captured[enemy_stack_pointer] = enemy_type[index];  // Store type FIRST
            enemy_captured_stack[enemy_stack_pointer] = enemy_type[index]; // Then store in stack
            enemy_stack_pointer += 1;  // THEN increment pointer
            number_enemies_captured += 1;
            total_enemies_in_1 -= 1;
            enemy_x_before_teleport[index] = enemy_x[index];
            enemy_y_before_teleport[index] = enemy_y[index];
            enemy_x[index] = 999;
            enemy_y[index] = 999;
            // Update score when enemy is captured
            scoring_system(index, enemy_type, score, damageTaken, level1_completed);
        }
    }
}

// Initialize_Enemy(0, enemy_x,4, 9, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y);
// a function to initialize 1 enemy with the parameters passed
// Modify the Initialize_Enemy function to set initial texture rects
void Initialize_Enemy(int index, float enemy_x[], float x_position, float y_position, float enemy_y[], int direction, int enemy_direction[], int type, int enemy_type[], float speed_x, float enemy_speed_x[], float speed_y, float enemy_speed_y[],  float enemy_x_before_teleport[], float enemy_y_before_teleport[], Sprite enemySprites[],  Texture &ghostRightTexture, Texture &ghostLeftTexture,  Texture &skeletonRightTexture, Texture &skeletonLeftTexture, Texture &chelnovRightTexture, Texture &chelnovLeftTexture,Texture &invisibleRightTexture, Texture &invisibleLeftTexture)
{
    enemy_x[index] = x_position * 64;
    enemy_y[index] = y_position * 64;
    enemy_speed_x[index] = speed_x;
    enemy_speed_y[index] = speed_y;
    enemy_direction[index] = direction;
    enemy_type[index] = type;
    enemy_x_before_teleport[index] = enemy_x[index];
    enemy_y_before_teleport[index] = enemy_y[index];
    
    // Setting initial texture rect based on enemy type and direction
    if (enemy_type[index] == 0) // Ghost
    {
        if (enemy_direction[index] == 1)
        {
            enemySprites[index].setTexture(ghostRightTexture);
            enemySprites[index].setTextureRect(IntRect(1158, 8, 48, 32));
        }
        else
        {
            enemySprites[index].setTexture(ghostLeftTexture);
            enemySprites[index].setTextureRect(IntRect(8, 8, 48, 32));
        }
    }
    else if (enemy_type[index] == 1) // Skeleton
    {
        if (enemy_direction[index] == 1)
        {
            enemySprites[index].setTexture(skeletonRightTexture);
            enemySprites[index].setTextureRect(IntRect(980, 34, 48, 38));
        }
        else
        {
            enemySprites[index].setTexture(skeletonLeftTexture);
            enemySprites[index].setTextureRect(IntRect(330, 34, 48, 38));
        }
    }
    else if (enemy_type[index] == 2) // Chelnov
    {
        if (enemy_direction[index] == 1)
        {
            enemySprites[index].setTexture(chelnovRightTexture);
            enemySprites[index].setTextureRect(IntRect(236, 5, 28, 37));
        }
        else
        {
            enemySprites[index].setTexture(chelnovLeftTexture);
            enemySprites[index].setTextureRect(IntRect(41, 5, 28, 37));
        }
    }
    else if (enemy_type[index] == 3) // Invisible
    {
        if (enemy_direction[index] == 1)
        {
            enemySprites[index].setTexture(invisibleRightTexture);
            enemySprites[index].setTextureRect(IntRect(902, 18, 32, 38));
        }
        else
        {
            enemySprites[index].setTexture(invisibleLeftTexture);
            enemySprites[index].setTextureRect(IntRect(156, 18, 32, 38));
        }
    }
    
    enemySprites[index].setScale(3, 3);
    enemySprites[index].setPosition(enemy_x[index], enemy_y[index]);
}

//made a functionn (cleaning main also will need for other levels )
void initialize_enemies_for_level1(float enemy_x[], float enemy_y[], int enemy_direction[], int enemy_type[], 
                                   float enemy_speed_x[], float enemy_speed_y[], float enemy_x_before_teleport[], 
                                   float enemy_y_before_teleport[], Sprite enemySprites[],
                                   Texture &ghostRightTexture, Texture &ghostLeftTexture,
                                   Texture &skeletonRightTexture, Texture &skeletonLeftTexture,
                                   Texture &chelnovRightTexture, Texture &chelnovLeftTexture,
                                   Texture &invisibleRightTexture, Texture &invisibleLeftTexture)
{

    Initialize_Enemy(0, enemy_x, 3, 2, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    Initialize_Enemy(1, enemy_x, 14,2, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(2, enemy_x, 2, 4, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(3, enemy_x, 2,10 , enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(4, enemy_x, 4, 7, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(5, enemy_x, 15, 7, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    Initialize_Enemy(6, enemy_x, 13, 10, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    Initialize_Enemy(7, enemy_x, 5, 12, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    
    Initialize_Enemy(8, enemy_x, 12, 12, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(9, enemy_x, 6, 9, enemy_y, -1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(10, enemy_x,4 , 10, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(11, enemy_x, 11, 7, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y, 
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture, 
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
}

void initialize_enemies_for_level2(float enemy_x[], float enemy_y[], int enemy_direction[], int enemy_type[], 
                                   float enemy_speed_x[], float enemy_speed_y[], float enemy_x_before_teleport[], 
                                   float enemy_y_before_teleport[], Sprite enemySprites[],
                                   Texture &ghostRightTexture, Texture &ghostLeftTexture,
                                   Texture &skeletonRightTexture, Texture &skeletonLeftTexture,
                                   Texture &chelnovRightTexture, Texture &chelnovLeftTexture,
                                   Texture &invisibleRightTexture, Texture &invisibleLeftTexture,int layout, bool enemy_captured[])
{
    switch(layout){

    case 0:{

    Initialize_Enemy(0, enemy_x, 3, 2, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(1, enemy_x, 1, 5, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(2, enemy_x, 15,2 , enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(3, enemy_x, 7, 12, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(4, enemy_x, 2, 8, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    Initialize_Enemy(5, enemy_x, 5, 11, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    Initialize_Enemy(6, enemy_x, 15, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(7, enemy_x, 13,4, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(8, enemy_x, 1, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(9, enemy_x, 9, 2, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(10, enemy_x, 1, 11, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(11, enemy_x, 9, 10, enemy_y, -1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    break;
}
     case 1:{
        //for layout 2
    

    Initialize_Enemy(0, enemy_x, 3, 2, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
  
    Initialize_Enemy(1, enemy_x, 1, 5, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
 
    Initialize_Enemy(2, enemy_x, 14,12 , enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    //
    Initialize_Enemy(3, enemy_x, 7, 12, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

        Initialize_Enemy(4, enemy_x, 2, 8, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(5, enemy_x, 5, 11, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(6, enemy_x, 15, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(7, enemy_x, 13,4, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(8, enemy_x, 1, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(9, enemy_x, 9, 2, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
   
    Initialize_Enemy(10, enemy_x, 1, 11, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
   
    Initialize_Enemy(11, enemy_x, 9, 10, enemy_y, -1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);//lala 
        break;
    }
    case 2:{
    
    Initialize_Enemy(0, enemy_x, 3, 2, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(1, enemy_x, 13, 10, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(2, enemy_x, 14,12 , enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(3, enemy_x, 7, 12, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(4, enemy_x, 2, 8, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(5, enemy_x, 5, 11, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(6, enemy_x, 12,9 , enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(7, enemy_x, 13,4, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(8, enemy_x, 2, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(9, enemy_x, 9, 2, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(10, enemy_x, 15, 7, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
 
    Initialize_Enemy(11, enemy_x, 9, 10, enemy_y, -1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);//lala 
        break;
    }
    case 3 :{
        
    Initialize_Enemy(0, enemy_x, 3, 2, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(1, enemy_x, 2, 5, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    
    Initialize_Enemy(2, enemy_x, 14,2 , enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
   
    Initialize_Enemy(3, enemy_x, 7, 12, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
   
    Initialize_Enemy(4, enemy_x, 2, 8, enemy_y, 1, enemy_direction, 0, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(5, enemy_x, 6, 11, enemy_y, 1, enemy_direction, 1, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    
    Initialize_Enemy(6, enemy_x, 4, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(7, enemy_x, 13,4, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(8, enemy_x, 10, 8, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(9, enemy_x, 9, 2, enemy_y, 1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);

    Initialize_Enemy(10, enemy_x, 15, 5, enemy_y, 1, enemy_direction, 2, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
    

    Initialize_Enemy(11, enemy_x, 9, 10, enemy_y, -1, enemy_direction, 3, enemy_type, 2.0f, enemy_speed_x, 0.0f, enemy_speed_y,
                     enemy_x_before_teleport, enemy_y_before_teleport,
                     enemySprites, ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                     chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);//lala 
        break;
    }

}
}


//function that handles all the drawing of the sprites blah blah
void draw_enemies(RenderWindow &window, Sprite enemySprites[], bool enemy_captured[], float enemy_x[], float enemy_y[])
{
    for (int i = 0; i < 12; i++)
    {
        if (!enemy_captured[i]) //if not captured only then draw it
        {
            enemySprites[i].setPosition(enemy_x[i], enemy_y[i]);
            window.draw(enemySprites[i]);
        }
    }
}
// function for the character selection screen
int charSelect(  bool &yellowSelected,bool &greenSelected)
{
    RenderWindow charSelectwindow(VideoMode(screen_x, screen_y), "Character Select");
    Texture charSelectTex;
    charSelectTex.loadFromFile("Data/Assets/cbg.png"); // giving bg to the character select window

    Texture yellowTex;
    yellowTex.loadFromFile("Data/Assets/playerRight.png");


    Texture greenTex;
    greenTex.loadFromFile("Data/Assets/player.png"); //green player

    Sprite charSelectSprite;
    charSelectSprite.setTexture(charSelectTex);
    charSelectSprite.setPosition(0, 0);

    // REVIEW THIS KAZIM ALI
    charSelectSprite.setScale(static_cast<float>(screen_y) / charSelectTex.getSize().y, static_cast<float>(screen_y) / charSelectTex.getSize().y);
    // REVIEW THIS KAZIM

    Sprite yellowSprite;
    yellowSprite.setTexture(yellowTex);
    yellowSprite.setTextureRect(IntRect(1104,231,32,39));
    yellowSprite.setScale(4,4); //setting the scale and position of the first player
    yellowSprite.setPosition(170, 100);

    Sprite greenSprite;
    greenSprite.setTexture(greenTex);
    greenSprite.setScale(5,5); //setting the scale and position of the second player
    greenSprite.setPosition(740, 90);

    Font font;
    font.loadFromFile("Data/Assets/smalle.ttf");
    Text instructionText;
    instructionText.setFont(font);
    instructionText.setString("Press 1 for Yellow Player\nPress 2 for Green Player");
    instructionText.setCharacterSize(30);
    instructionText.setStyle(Text::Bold);
    instructionText.setOutlineColor(Color::Black);
    instructionText.setOutlineThickness(2);
    instructionText.setFillColor(Color::Green);
    instructionText.setPosition(400, 80);

  

    //checking the inputs for selections
    while (charSelectwindow.isOpen())
    {
        Event ev;
        while (charSelectwindow.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
                charSelectwindow.close();
        }

        //checking what player has been picked by the user
        if (Keyboard::isKeyPressed(Keyboard::Num1))
        {
            yellowSelected = true;
            greenSelected = false;
            return 1;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Num2))
        {
            greenSelected = true;
            yellowSelected = false;
            return 2;
        }

        charSelectwindow.clear();
        charSelectwindow.draw(charSelectSprite);
        charSelectwindow.draw(yellowSprite);
        charSelectwindow.draw(greenSprite);
        charSelectwindow.draw(instructionText);
        charSelectwindow.display();
    }
    return 0;
}

//skeleton code ala function i aint yapping about dis
void display_level_1(RenderWindow &window, char **lvl, Texture &bgTex,bool level1_completed ,Sprite &bgSprite, Texture &blockTexture, Sprite &blockSprite, const int height, const int width, const int cell_size,int layout,Texture &bgLevel2,Texture &blockLevel2 )
{ //making borders
    if (!level1_completed){
     for (int j = 0; j < width; j++)
    {
        lvl[0][j] = '#';
    }
    for (int j = 0; j < width; j++)
    {
        lvl[13][j] = '#';
    }
    for (int j = 0; j < height; j++)
    {
        lvl[j][0] = '#';
    }
    for (int j = 0; j < height; j++)
    {
        lvl[j][17] = '#';
    }
    // end of makig broders

    // making the level 1
    for(int j=4;j<=15;j++){
        lvl[3][j]='#';
    }
    for(int j=1;j<5;j++){
        lvl[5][j]='#';
    }
    for(int j=4;j<=15;j++){
        lvl[8][j]='#';
    }
    for(int j=1;j<5;j++){
        lvl[11][j]='#';
    }
    for(int j=13;j<17;j++){
        lvl[11][j]='#';
    }
 for(int j=13;j<17;j++){
        lvl[5][j]='#';
    }
 for(int j=8;j<11;j++){
     lvl[6][j]='#';
        }

}
else {
display_level_2(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, height, width, cell_size, level1_completed, layout,bgLevel2,blockLevel2);
return;
}

    window.draw(bgSprite);

    for (int i = 0; i < height; i += 1)
    {
        for (int j = 0; j < width; j += 1)
        {
            if (lvl[i][j] == '#')
            {
                blockSprite.setPosition(j * cell_size, i * cell_size);
                window.draw(blockSprite);
            }
        }
    }
}

//same here
void player_gravity(char **lvl, float &offset_y, float &velocityY, bool &onGround, const float &gravity, float &terminal_Velocity, float &player_x, float &player_y, const int cell_size, int &Pheight, int &Pwidth, bool &ignorePlatforms)
{
    offset_y = player_y;
    offset_y += velocityY;

    char bottom_left_down = lvl[static_cast<int>(offset_y + Pheight) / cell_size][static_cast<int>(player_x) / cell_size];
    char bottom_right_down = lvl[static_cast<int>(offset_y + Pheight) / cell_size][static_cast<int>(player_x + Pwidth) / cell_size];
    char bottom_mid_down = lvl[static_cast<int>(offset_y + Pheight) / cell_size][static_cast<int>(player_x + Pwidth / 2) / cell_size];

    // If ignorePlatforms is true, skip ground collision check (allow falling through)
    if (!ignorePlatforms && (bottom_left_down == '#' || bottom_mid_down == '#' || bottom_right_down == '#'))
    {
        onGround = true;
        int platformRow = static_cast<int>(offset_y + Pheight) / cell_size;
        player_y = (platformRow * cell_size) - Pheight;
        velocityY = 0;
    }
    else
    {
        player_y = offset_y;
        onGround = false;
       
        // If we're ignoring platforms, check if we've fallen past the platform
        if (ignorePlatforms)
        {
            // Check if there are no blocks directly below the player
            if (bottom_left_down != '#' && bottom_mid_down != '#' && bottom_right_down != '#')
            {
                // Check a bit further below to ensure we're completely past the platform
                int checkRow = static_cast<int>(player_y + Pheight + 10) / cell_size;
                if (checkRow < 14)
                {
                    char checkBelowLeft = lvl[checkRow][static_cast<int>(player_x) / cell_size];
                    char checkBelowRight = lvl[checkRow][static_cast<int>(player_x + Pwidth) / cell_size];
                    char checkBelowMid = lvl[checkRow][static_cast<int>(player_x + Pwidth / 2) / cell_size];
                   
                    // If no blocks below, we've passed through - reset the flag
                    if (checkBelowLeft != '#' && checkBelowMid != '#' && checkBelowRight != '#')
                    {
                        ignorePlatforms = false; // Reset flag once we've passed through
                    }
                }
            }
        }
    }

    if (!onGround)
    {
        velocityY += gravity;
        if (velocityY >= terminal_Velocity)
            velocityY = terminal_Velocity;
    }
    int top_row = static_cast<int>(offset_y) / cell_size;
    if (top_row <= 0 && velocityY < 0)
    {                                   // Moving upward and hitting top border
        player_y = (1 * cell_size) + 1; // Position just below row 0
        velocityY = 0;                  // Stop upward movement
        return;
    }
}

//totally did not copy pasted player_gravity function turst me bro
void enemy_gravity(int index, char **lvl, const float &gravity, float &terminal_Velocity, float enemy_x[], float enemy_y[], const int cell_size, int &Eheight, int &Ewidth, float enemy_speed_y[], bool enemy_onGround[])
{

    float offset_y = enemy_y[index] + enemy_speed_y[index]; //setting the offset
    //offset is just checking the next position of the enemy, before it is there

    //the pixels of the next position of the enemy are converted into indexes of the lvl array
    char bottom_left_down = lvl[static_cast<int>(offset_y + Eheight) / cell_size][static_cast<int>(enemy_x[index]) / cell_size];
    char bottom_right_down = lvl[static_cast<int>(offset_y + Eheight) / cell_size][static_cast<int>(enemy_x[index] + Ewidth) / cell_size];
    char bottom_mid_down = lvl[static_cast<int>(offset_y + Eheight) / cell_size][static_cast<int>(enemy_x[index] + Ewidth / 2) / cell_size];

    // now we check if the next pixels are '#' or not, which just means if there is a block
    // or no
    if (bottom_left_down == '#' || bottom_mid_down == '#' || bottom_right_down == '#')
    {
        enemy_onGround[index] = true; // there is a block then we set OnGround to true
        int platformRow = static_cast<int>(offset_y + Eheight) / cell_size;
        // finding out the row, offset_y is forexample 600 and the height is 102
        // so 702/64 -> converts into index
        enemy_y[index] = (platformRow * cell_size) - Eheight;
        // we store that position in the enemy_y[index] position by converting the
        // exact position of the row into pixels
        enemy_speed_y[index] = 0;
        // now its on a platform so vy = 0
    }
    else
    {
        // if there is no '#' below the enemy then it must not be on the ground
        //  so it must be falling
        enemy_y[index] = offset_y;
        enemy_onGround[index] = false;
    }
    // if the enemy is indeed falling then we make sure to clamp it's max falling vel
    if (!enemy_onGround[index])
    {
        enemy_speed_y[index] += gravity;
        if (enemy_speed_y[index] >= terminal_Velocity)
            enemy_speed_y[index] = terminal_Velocity;
    }
}
//function that makes the enemies moooooooooooooove
void update_enemy_movement(int index, char **lvl, const int cell_size, float enemy_x[], float enemy_y[], float enemy_speed_x[], int enemy_direction[], bool enemy_captured[], int Eheight, int Ewidth, bool enemy_onGround[])
{
    if (enemy_captured[index])
        return;// if the enemy is captured we dont need to update its movement yk yk

    //mapping enemies pixel coordinates into integer indexes for lvl arr
    int current_row = static_cast<int>(enemy_y[index] + Eheight) / cell_size;
    int next_col_right = static_cast<int>((enemy_x[index] + (Ewidth))) / cell_size;
    int next_col_left = static_cast<int>((enemy_x[index])) / cell_size;

    int current_row_middle = static_cast<int>(enemy_y[index] + (Eheight / 2)) / cell_size;
    int current_row_top = static_cast<int>(enemy_y[index]) / cell_size;

    if (enemy_direction[index] == 1)
    { // moving right
        // if hidding the boundary of if the next col below it isnt a '#'
        if (next_col_right > 16 || lvl[current_row][next_col_right] != '#' || lvl[current_row_middle][next_col_right] == '#' || lvl[current_row_top][next_col_right] == '#')
        {
            enemy_direction[index] = -1;
            //if going right then make the speed negative so it go left
            if (enemy_speed_x[index] > 0)
            {
                enemy_speed_x[index] = enemy_speed_x[index] * -1.0f;
            }
        }
    }
    else if (enemy_direction[index] == -1)
    { //moving left
        //if hitting the left boundary or if the next col isnt a '#'
        if (next_col_left < 1 || lvl[current_row][next_col_left] != '#' || lvl[current_row_middle][next_col_left] == '#' || lvl[current_row_top][next_col_left] == '#')
        {
            enemy_direction[index] = 1;
            if (enemy_speed_x[index] < 0)
            {
                enemy_speed_x[index] = enemy_speed_x[index] * -1.0f;
            }
        }
    }
    enemy_x[index] += enemy_speed_x[index];

    //---------------------------------For invisible man in level 2------------------------------------------------------------------
    //LMFAO YEAH I AINT ADDING THIS I QUIT
}
//handles player's horizontal collision with the blocks taa k larka vich na hojaye blocks k
void handleHorizontalCollision(char **lvl, float &player_x, float &player_y, int &Pwidth, int &Pheight, const int cell_size, float move_amount, float &velocityY)
{
    // int top_row = static_cast<int>(player_y) / cell_size;
    int mid_row = static_cast<int>(player_y + Pheight / 2) / cell_size;
    int bottom_row = static_cast<int>(player_y + Pheight - 1) / cell_size;
    if (move_amount > 0)//if moving right
    {
        int right_col = static_cast<int>(player_x + Pwidth) / cell_size;

        if (lvl[mid_row][right_col] == '#' || lvl[bottom_row][right_col] == '#')
        {
            player_x = (right_col * cell_size) - Pwidth - 1;
        }
    }
    else if (move_amount < 0)//if moving left
    {
        int left_col = static_cast<int>(player_x) / cell_size;

        if ( lvl[mid_row][left_col] == '#' || lvl[bottom_row][left_col] == '#')
        {
            player_x = ((left_col + 1) * cell_size) + 1;//new position x
        }
    }
}

int main(){  
    bool yellowSelected = false;
    bool greenSelected = false;
    srand(time(0));
     int timer=0;
int frameCounter=0;
    int level2Timer=0; //to track level 2 ka time
    int level2FrameCounter=0; //time is calcualted on frames so tracking frames
    bool level1TimeBonusAwarded = false; //if bonus for lvl 1 awarded
    bool level2TimeBonusAwarded = false; //^ same thing for lvl 2
    bool made_so_reset_runs_once=true;
    int layout = rand() % 4;//random layout for level 2
     int currentLevel = 1;
    int currentEnemyFrame[12] = {0};//an array for the 12 enemies frames counting indexes
    int animationEnemyFrameCounter[12] = {0};//for the 12 enemies the frames their current frame has been on for
    int vacuumScale = 3;//increases when power power up is picked up
    bool gameover = false;
    bool damageTaken = false;
    int score = 0;
    bool level1_completed = false;
    int range = 3;//range for shooting enemies
    srand(time(0));//to randomly drop power ups
    //all the power up stuff
    int powerUpType[12];
    float power_x[12];
    float power_y[12];
    bool powerUpSpawned[12] = {false};
    // randomly assigning powerup types
    srand(time(0));
    for (int i = 0; i < 12; i++)
    {
        powerUpType[i] = rand() %4;
    }

    int total_enemies_in_1 = 12;
    int previousEnemyDirection[12] = {0};//used in animation, when enemy chnges direction
    int enemy_captured_stack[12];//i think this should just be 3
    int enemy_stack_pointer = 0;//index for the stack
    int previousDirection = -1;//player's previous direction set to -1 (which is equal to current direction at the start player_direction = -1)
    int currentFrame = 0; // to check which frame we are currently on for the player
    int animationFrameCounter = 0;//counting the player's current frame's frames
    bool isDying = false; // track if player is currently dying
    int dyingAnimationFrame = 0; // current frame of dying animation
    int dyingAnimationCounter = 0; // counter for dying animation
    int dyingTotalFrames = 0; // total frames elapsed during death (for 2 second delay)
    float death_x = 0, death_y = 0; // store position where player died
    const int framesPerAnimation = 6; //change the sprite every 6 in game frames
    bool movingRight = false;
    bool movingLeft = false;

    int player_direction = -1; // left -1, right 1
    int player_sprite = 99;    // if 2, right moving, if -2 left moving, if -1 the inbetween wala left, 1 right in between
    const int enemies_in_level1 = 12;
    // parallel arrays to store everything about each enemy
    float enemy_x[enemies_in_level1]; // array of size 12 for x coordinate of all enemeies
    float enemy_y[enemies_in_level1]; // array of size 12 for y coordinate of all enemies
    float enemy_x_before_teleport[enemies_in_level1];
    float enemy_y_before_teleport[enemies_in_level1];
    float enemy_speed_x[enemies_in_level1];// array of size 12 for horizontal speed of all enemies
    float enemy_speed_y[enemies_in_level1];//vertical speed - might be needed for skeleton jump stuff
    bool enemy_onGround[enemies_in_level1] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};//onGround or not
    int enemy_direction[enemies_in_level1];// 1 going right, -1 going left
    int enemy_type[enemies_in_level1];// ghost 1 or skeleton 0
    bool enemy_captured[enemies_in_level1] = {};// if enemy is alive or captured, true/false
    int type_enemy_captured[enemies_in_level1] = {0,0,0,0,0,0,0,0,0,0,0,0}; // initialized with 2 because 1 n 0 are ghost or skeletons
    int number_enemies_captured = 0;

    int selectedChar = charSelect(yellowSelected, greenSelected);
    if (selectedChar == 0)
    {
        return 0;//kill the game on 0
    }
    RenderWindow window(VideoMode(screen_x, screen_y), "Tumble-POP", Style::Resize);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
    const int cell_size = 64;
    const int height = 14;
    const int width = 18;
    char **lvl;
    Texture bgTex;
    Sprite bgSprite;
    Texture blockTexture;
    Sprite blockSprite;
    bgTex.loadFromFile("Data/Assets/bg.png");
    bgSprite.setTexture(bgTex);
    bgSprite.setPosition(0, 0);
    // bgSprite.setScale(,);
    // review this code

// this is correct 
    bgSprite.setScale((float)screen_y / bgTex.getSize().y * 1.2f, (float)screen_y / bgTex.getSize().y * 1.4f);
    // review this code

    blockTexture.loadFromFile("Data/Assets/blocks.jpg");
    blockSprite.setTexture(blockTexture);
    blockSprite.setTextureRect(IntRect(196,55,64,64));

    Texture bgLevel2;
    bgLevel2.loadFromFile("Data/Assets/bglvl2.png");

    Texture blockLevel2;
    blockLevel2.loadFromFile("Data/Assets/blocks.jpg");

    Music lvlMusic;
    lvlMusic.openFromFile("Data/Assets/bgmusic.ogg");
    lvlMusic.setVolume(70);
    lvlMusic.play();
    lvlMusic.setLoop(true);

    float player_x = 576;
    float player_y = 320;
    float speed = 5;
    float jump_height = 20;

    const float jumpStrength = -20;
    const float gravity = 1;

    bool isJumping = false;

    Texture PlayerTexture;
    Sprite PlayerSprite;
    //load player texture based on selection
    if (yellowSelected)
    {
        PlayerTexture.loadFromFile("Data/Assets/playerRight.png");
        PlayerSprite.setTexture(PlayerTexture);
        PlayerSprite.setTextureRect(IntRect(1104,231,32,39));
        PlayerSprite.setScale(3,3);
    }
    else if (greenSelected)
    {
        PlayerTexture.loadFromFile("Data/Assets/playerRight.png");
        PlayerSprite.setTexture(PlayerTexture);
        PlayerSprite.setScale(3,3);
    }
    

    PlayerSprite.setPosition(player_x, player_y);

    //---------------------------------------------

    Sprite enemySprites[12];//array to handle all 12 sprites for enemies

    //setting right n left textures for animation n movement purposes

    Texture skeletonRightTexture;
    Texture skeletonLeftTexture;
    skeletonRightTexture.loadFromFile("Data/Assets/skeletonFacingRight.png");
    skeletonLeftTexture.loadFromFile("Data/Assets/skeletonFacingLeft.png");

    Texture ghostRightTexture;
    Texture ghostLeftTexture;
    ghostRightTexture.loadFromFile("Data/Assets/GhostFacingRight.png");
    ghostLeftTexture.loadFromFile("Data/Assets/GhostFacingLeft.png");

    Texture chelnovRightTexture;
    chelnovRightTexture.loadFromFile("Data/Assets/ChelnovRight.png");
    Texture chelnovLeftTexture;
    chelnovLeftTexture.loadFromFile("Data/Assets/ChelnovLeft.png");


    Texture invisibleRightTexture;
    invisibleRightTexture.loadFromFile("Data/Assets/invisibleRight.png");
    Texture invisibleLeftTexture;
    invisibleLeftTexture.loadFromFile("Data/Assets/invisibleLeft.png");
   
    //iitialize enemies first level
    if(!level1_completed)
   initialize_enemies_for_level1(enemy_x, enemy_y, enemy_direction, enemy_type, enemy_speed_x, enemy_speed_y, 
                                  enemy_x_before_teleport, enemy_y_before_teleport, enemySprites,
                                  ghostRightTexture, ghostLeftTexture, skeletonRightTexture, skeletonLeftTexture,
                                  chelnovRightTexture, chelnovLeftTexture, invisibleRightTexture, invisibleLeftTexture);
   
// ---------------------------------------------------------------------------ShoOoOoOoOoOoOot-------------------------------------------------------

//initialize the shooting rects
bool enemyIsShot[12] = {false};
float shotEnemy_x[12];
float shotEnemy_y[12];
float shotEnemy_speed[12];
int shotEnemy_type[12];
float shootSpeed = 8.0f;

Texture ghostShootTextureRight;
Texture skeletonShootTextureRight;
Texture chelnovShootTextureRight;
Texture invisibleShootTextureRight;

ghostShootTextureRight.loadFromFile("Data/Assets/GhostFacingRight.png");
skeletonShootTextureRight.loadFromFile("Data/Assets/skeletonFacingRight.png");
chelnovShootTextureRight.loadFromFile("Data/Assets/ChelnovRight.png");
invisibleShootTextureRight.loadFromFile("Data/Assets/invisibleRight.png");

Sprite ghostShootSpriteRight;
Sprite skeletonShootSpriteRight;
Sprite chelnovShootSpriteRight;
Sprite invisibleShootSpriteRight;

ghostShootSpriteRight.setTexture(ghostShootTextureRight);
ghostShootSpriteRight.setTextureRect(IntRect(110,8, 31, 31));
ghostShootSpriteRight.setScale(3, 3);

skeletonShootSpriteRight.setTexture(skeletonShootTextureRight);
skeletonShootSpriteRight.setTextureRect(IntRect(150,40, 31, 31));
skeletonShootSpriteRight.setScale(3, 3);

chelnovShootSpriteRight.setTexture(chelnovShootTextureRight);
chelnovShootSpriteRight.setTextureRect(IntRect(147,135,26,32));
chelnovShootSpriteRight.setScale(3,3);

invisibleShootSpriteRight.setTexture(invisibleShootTextureRight);
invisibleShootSpriteRight.setTextureRect(IntRect(112,25,31,29));
invisibleShootSpriteRight.setScale(3,3);

//initialize shooting arrays stuff
for (int i = 0; i < 12; i++) {
    enemyIsShot[i] = false;
    shotEnemy_x[i] = 0;
    shotEnemy_y[i] = 0;
    shotEnemy_speed[i] = 0;
    shotEnemy_type[i] = 0;
}
    Texture playerRightTexture;
    Texture playerLeftTexture;
    playerRightTexture.loadFromFile("Data/Assets/playerRight.png");
    playerLeftTexture.loadFromFile("Data/Assets/playerLeft.png");
    
    //end of shooting rects

    Texture powerTexture;
    powerTexture.loadFromFile("Data/Assets/playerLeft.png");
    Sprite powerSprite[12];//an array to handle all sprites for the power ups

    //sprite initilizations for vacuum right n left directions
    Sprite vacuumSpriteRight;
    Texture vacuumTextureRight;
    // Load vacuum textures based on selection
    vacuumTextureRight.loadFromFile("Data/Assets/playerRight.png");
    vacuumSpriteRight.setTexture(vacuumTextureRight);
    Sprite vacuumSpriteLeft;
    Texture vacuumTextureLeft;
    vacuumTextureLeft.loadFromFile("Data/Assets/playerLeft.png");
    vacuumSpriteLeft.setTexture(vacuumTextureLeft);

    bool onGround = false;
    bool ignorePlatforms = false; // Flag to allow dropping through platforms
    int player_tries = 3;
    float offset_x = 0;
    float offset_y = 0;
    float velocityY = 0;
    float terminal_Velocity = 20;
    int PlayerHeight = 102;
    int PlayerWidth = 96;
    int EnemyHeight = 102;
    int EnemyWidth = 96;

       if(greenSelected){
        speed = speed * 1.5;
    }
    if(yellowSelected){
        range = range * 1.2;
    }

    lvl = new char *[height];
    for (int i = 0; i < height; i += 1)
    {
        lvl[i] = new char[width];
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            lvl[i][j] = ' ';
        }
    }

    //--------------------------------------------------starting of the game -------------------------------------
    Event ev;
    while (window.isOpen())
    {
        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
            {
                window.close();
            }
            if (Keyboard::isKeyPressed(Keyboard::S))
            {
                ignoreblock(lvl, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, height, ignorePlatforms, onGround);
            }
             if (ev.type == Event::KeyPressed){
        {
            if(ev.key.code == Keyboard::K){
            if (number_enemies_captured > 0)
            {
               
       shootEnemy(enemy_captured_stack, enemy_stack_pointer, player_direction,
                   player_x, player_y, type_enemy_captured,
                   enemyIsShot, shotEnemy_x, shotEnemy_y, shotEnemy_speed, shotEnemy_type, shootSpeed);
        number_enemies_captured -= 1;
            }
            cout << "enemies: " << number_enemies_captured << endl;
        }}}

            if (!isDying && Keyboard::isKeyPressed(Keyboard::W) && onGround)
            //if player on ground and presses jump key then jmp
            {
                onGround = false;
                velocityY = jumpStrength;
            }
            if (!isDying && Keyboard::isKeyPressed(Keyboard::Space))
            {
                //loop all enemies and call shoot for each single one of them
                if (Keyboard::isKeyPressed(Keyboard::Space))
                {
                    if (Keyboard::isKeyPressed(Keyboard::Right) && Keyboard::isKeyPressed(Keyboard::D))
                    {
                        // Draw vacuum facing right when
                        vacuumEffect(PlayerSprite, 1, vacuumTextureLeft, vacuumTextureRight,vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window, vacuumScale);
                    }
                    else if (Keyboard::isKeyPressed(Keyboard::Left) && Keyboard::isKeyPressed(Keyboard::A))
                    {
                        //draw vacuum facing left
                        vacuumEffect(PlayerSprite, -1, vacuumTextureLeft, vacuumTextureRight,  vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window,vacuumScale);
                    }

                    //check if there is an enemy nearby
                    for (int i = 0; i < enemies_in_level1; i++)
                    {
                        suckEnemy(lvl, i, enemy_x, enemy_y, player_x, player_y, player_direction,cell_size, EnemyHeight, number_enemies_captured, type_enemy_captured, enemy_type, enemy_captured, enemy_captured_stack, enemy_stack_pointer,total_enemies_in_1, range, enemy_x_before_teleport, enemy_y_before_teleport,PlayerSprite, vacuumTextureLeft, vacuumTextureRight, vacuumSpriteLeft, vacuumSpriteRight, window, vacuumScale, score, damageTaken, level1_completed);
                    }
                }
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {//close game
            window.close();
        }
        window.clear();
        checklevelstate(enemy_captured, level1_completed, currentLevel, player_x, player_y,score,damageTaken,timer, level1TimeBonusAwarded);
        
        //check for level 2 completion
        if (currentLevel == 2)
        {
            int captured_count = 0;
            for (int i = 0; i < 12; i++)
            {
                if (enemy_captured[i])
                    captured_count++;
            }
            if (captured_count == 12 && !level2TimeBonusAwarded)
            {
                // Award time bonus for level 2 completion
                timeScoreboard(score, level2Timer, 2, level2TimeBonusAwarded);
            }
        }
        
        // Reinitialize everything when transitioning to level 2
        if (currentLevel == 2 && made_so_reset_runs_once)
        {
            //reset timer when starting level 2
            level2Timer = 0;
            level2FrameCounter = 0;
            level2TimeBonusAwarded = false;
            
        reinitializeEverythingForLevel2(enemy_x, enemy_y, enemy_direction, enemy_type, enemy_speed_x, enemy_speed_y, 
                                enemy_x_before_teleport, enemy_y_before_teleport, enemy_captured, enemy_onGround, 
                                type_enemy_captured, enemy_captured_stack, player_x, player_y, player_direction, 
                                player_tries, powerUpSpawned, power_x, power_y, powerUpType,
                                vacuumScale, gameover, damageTaken, score, level1_completed, range, currentLevel,
                                number_enemies_captured, enemy_stack_pointer, total_enemies_in_1, 
                                enemyIsShot, shotEnemy_x, shotEnemy_y, shotEnemy_speed, shotEnemy_type, damageTaken,
                                enemySprites, 
                                ghostRightTexture, ghostLeftTexture,  
                                skeletonRightTexture, skeletonLeftTexture,
                                chelnovRightTexture, chelnovLeftTexture,
                                invisibleRightTexture, invisibleLeftTexture,layout);
            
            //reinitialize enemy sprites for level 2
            made_so_reset_runs_once = false; //running once
        }
        
        if(currentLevel==1)
        display_level_1(window, lvl, bgTex, level1_completed, bgSprite, blockTexture, blockSprite, height, width, cell_size,layout,bgLevel2,blockLevel2);
        else if(currentLevel==2)
        display_level_2( window, lvl, bgTex, bgSprite, blockTexture, blockSprite, height, width, cell_size, level1_completed, layout,bgLevel2,blockLevel2);
        else;//for further levels if we make them:p
        //AS OF 8pM 7 DEC WE AINT MAKING LEVELS GANG TS TUFF

        // no apply gravity when dying
        if (!isDying) {
            player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, ignorePlatforms);
        }
        
        //update and display timer based on current level
        if (currentLevel == 1)
        {
            displaytimer(window, timer, frameCounter);
        }
        else if (currentLevel == 2)
        {
            //ppdate level 2 timer
            level2FrameCounter++;
            if (level2FrameCounter >= 60)
            {
                level2Timer++;
                level2FrameCounter = 0;
            }
            displaytimer(window, level2Timer, level2FrameCounter);
        }
        if (gameover)
        {
            gameover_screen(window, gameover);
            break; // end loop
        }

        //check enemy gravity n movement for all uncaptured enemies
        for (int i = 0; i < enemies_in_level1; i++)
        {
            if (!enemy_captured[i])
            {
                enemy_gravity(i, lvl, gravity, terminal_Velocity, enemy_x, enemy_y, cell_size, EnemyHeight, EnemyWidth, enemy_speed_y, enemy_onGround);
                update_enemy_movement(i, lvl, cell_size, enemy_x, enemy_y, enemy_speed_x, enemy_direction, enemy_captured, EnemyHeight, EnemyWidth, enemy_onGround);
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Space))
        {
            if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
            {
                //draw vacuum facing right
                vacuumSpriteRight.setPosition(player_x + 50, player_y + 30); //trial n error values
                vacuumEffect(PlayerSprite, 1, vacuumTextureLeft, vacuumTextureRight,
                             vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window, vacuumScale);
            }
            else if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
            {
                //draw vacuum facing left
                vacuumSpriteLeft.setPosition(player_x - 50, player_y + 30); //even trial n error didnt work gng
                vacuumEffect(PlayerSprite, -1, vacuumTextureLeft, vacuumTextureRight,
                             vacuumSpriteLeft, vacuumSpriteRight, player_x, player_y, window, vacuumScale);
            }

            // Then check for enemy sucking
            for (int i = 0; i < enemies_in_level1; i++)
            {
                suckEnemy(lvl, i, enemy_x, enemy_y, player_x, player_y, player_direction, cell_size, EnemyHeight, number_enemies_captured, type_enemy_captured, enemy_type, enemy_captured, enemy_captured_stack, enemy_stack_pointer, total_enemies_in_1, range, enemy_x_before_teleport, enemy_y_before_teleport,  PlayerSprite, vacuumTextureLeft, vacuumTextureRight, vacuumSpriteLeft, vacuumSpriteRight, window, vacuumScale, score, damageTaken, level1_completed);
            }
            
        }

        for (int i = 0; i < 12; i++)
        {
            powerSprite[i].setTexture(powerTexture);
        }

        for (int i = 0; i < 12; i++)
        {
            enemyAnimation(i, window,enemySprites[i], enemy_direction,
                           previousEnemyDirection, currentEnemyFrame, animationEnemyFrameCounter,
                           ghostRightTexture, ghostLeftTexture, skeletonRightTexture,
                           skeletonLeftTexture, enemy_type,chelnovRightTexture,chelnovLeftTexture,invisibleRightTexture,invisibleLeftTexture);
        }
        draw_enemies(window, enemySprites, enemy_captured, enemy_x, enemy_y);

        for (int i = 0; i < 12; i++)
        {
            powerUps(powerUpType, powerUpSpawned, power_x, power_y, window, powerTexture, i, enemy_x_before_teleport, enemy_y_before_teleport, enemy_captured, enemy_speed_x, enemy_speed_y, powerSprite);

            powerUpEffect(i, power_x, power_y, powerUpType, player_x, player_y, range, player_tries, speed, powerSprite, vacuumScale);
        }
        // handleVerticalCollision(lvl, player_x, player_y, PlayerWidth, PlayerHeight, cell_size, velocityY);
        //prevent player movement when dying
        if (!isDying) {
            if (Keyboard::isKeyPressed(Keyboard::A))
            {

                if (Keyboard::isKeyPressed(Keyboard::W) && onGround)
                {
                    onGround = false;
                    velocityY = jumpStrength;
                }
                // PlayerSprite.setScale(3,3);
                movingLeft = true;
                movingRight = false;
                player_direction = -1;
                player_x = player_x - speed;
                handleHorizontalCollision(lvl, player_x, player_y, PlayerWidth, PlayerHeight, cell_size, -speed, velocityY);
            }
            else if (Keyboard::isKeyPressed(Keyboard::D))
            {
                if (Keyboard::isKeyPressed(Keyboard::W) && onGround)
                {
                    onGround = false;
                    velocityY = jumpStrength;
                }
                movingLeft = false;
                movingRight = true;
                player_direction = 1;
                player_x = player_x + speed;
                handleHorizontalCollision(lvl, player_x, player_y, PlayerWidth, PlayerHeight, cell_size, speed, velocityY);
            }
            else
            {
                movingLeft = false;
                movingRight = false;
            }
        } else {
            // Stop movement during death
            movingLeft = false;
            movingRight = false;
        }
        displayscore(window, score);
        displaylifes(window, player_tries);
        for (int i = 0; i < enemies_in_level1; i++)
        {
            playerEnemyCollision(window, player_tries, player_x, player_y, i, enemy_x, enemy_y, PlayerSprite, enemy_captured, damageTaken, gameover,greenSelected,PlayerTexture, isDying);
        }
        
        //dying animation
        if (isDying) {
            // Store death position when starting to die REST IN PEACE KING!!!!
            if (dyingTotalFrames == 0) {
                death_x = player_x;
                death_y = player_y;
                dyingAnimationFrame = 0;
                dyingAnimationCounter = 0;
            }
            //updatng dying
            dyingAnimation(greenSelected, PlayerSprite, PlayerTexture, dyingAnimationFrame, dyingAnimationCounter);
            
            //keep player at death position during animation
            PlayerSprite.setPosition(death_x, death_y);
            
            // Increment total frames
            dyingTotalFrames++;
            
            //respawning after 2secs
            if (dyingTotalFrames >= 120) {
                isDying = false;
                dyingTotalFrames = 0;
                dyingAnimationFrame = 0;
                dyingAnimationCounter = 0;
                //respawning character
                player_x = 576;
                player_y = 320;
                PlayerSprite.setPosition(player_x, player_y);
            }
        } else {
            for (int i = 0; i < 12; i++) {
                shotEnemyCollision(i, enemyIsShot, shotEnemy_x, shotEnemy_y, enemy_x, enemy_y,enemy_captured, enemy_x_before_teleport, enemy_y_before_teleport);
            }
            updateShotEnemies(enemyIsShot, shotEnemy_x, shotEnemy_y, shotEnemy_speed);
            drawShotEnemies(window, enemyIsShot, shotEnemy_x, shotEnemy_y, shotEnemy_type, ghostShootSpriteRight, skeletonShootSpriteRight,chelnovShootSpriteRight,invisibleShootSpriteRight);
            playerAnimate(currentFrame, animationFrameCounter, PlayerSprite, PlayerTexture, player_direction, movingRight, movingLeft, previousDirection, playerRightTexture, playerLeftTexture,greenSelected,yellowSelected);
            PlayerSprite.setPosition(player_x, player_y);
        }
        
        window.draw(PlayerSprite);
        window.display();
    }

    lvlMusic.stop();
    for (int i = 0; i < height; i++)
    {
        delete[] lvl[i];
    }
    delete[] lvl;
    return 0;
}
