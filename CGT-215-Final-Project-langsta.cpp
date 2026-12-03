
// Final Project for CGT 215 recreates Space Invaders in C++ using SFML and SFPhysics with a new charge shot feature
// Utilizes code from the BalloonBuster project provided in the class Brightspace

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>
#include <fstream> // for file writing allows the game to read/write for remembering the high score
// The following weren't in the original balloonbuster code:
// cmath added for math equations like the square root and distance formulas for the charge shot
// ctime added for the random number generation for randomizing the project types and UFO point values and each game run time
#include <cmath>
#include <ctime>

using namespace std;
using namespace sf;
using namespace sfp;

const float KB_SPEED = 0.2;

//Loads textures if it's not succesful prints the error message below originally from the balloonbuster code
void LoadTex(Texture& tex, string filename) {
    if (!tex.loadFromFile(filename)) {
        cout << "Could not load " << filename << endl;
    }
}
// Controls player movement with the left and right arrow keys originally from the balloonbuster code
void MoveCrossbow(PhysicsSprite& crossbow, int elapsedMS) {
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        Vector2f newPos(crossbow.getCenter());
        newPos.x = newPos.x + (KB_SPEED * elapsedMS);
        crossbow.setCenter(newPos);
    }
    
    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        Vector2f newPos(crossbow.getCenter());
        newPos.x = newPos.x - (KB_SPEED * elapsedMS);
        crossbow.setCenter(newPos);
    }
}
// Helps center text currently unused
Vector2f GetTextSize(Text text) {
    FloatRect r = text.getGlobalBounds();
    return Vector2f(r.width, r.height);
}
// This class stores the values for the points for the different aliens
class Alien : public PhysicsSprite {
public:
    int points;

};
// Creates Shield class for the destrutible shields
// tells the shields what they need to store
class Shield
{
public:

    Image image;

    Texture texture;

    Sprite sprite;

    bool alive = true;
};
// Enumeration represents the shottype selections
// making it much easier to understand by using
// names instead of numbers
enum ShotType
{
    Rolling,
    Plunger,
    Squiggly
};
// Destroys a circular group of pixels in the shield 
// Receives which pixel the damage should occur and
// it's radius
// Updates the shield image to make the damage visible
void DamageShield(
    Shield& shield,
    int hitX,
    int hitY,
    int radius)
// checks the pixels surrounding the impact both horizontally
// and vertically
{
    for (int x = -radius;
        x <= radius;
        x++)
    {
        for (int y = -radius;
            y <= radius;
            y++)
        { // Circle equation allowing the damage to be circular
            if (x * x + y * y <=
                radius * radius)
            {
                int px = hitX + x;
                int py = hitY + y;
                // creates a boundary to prevent reading
                // outside the shield image
                if (px >= 0 &&
                    py >= 0 &&
                    px < (int)shield.image.getSize().x &&
                    py < (int)shield.image.getSize().y)
                {
                    // destroys the pixel
                    shield.image.setPixel(
                        px,
                        py,
                        Color::Transparent);
                }
            }
        }
    }


    // updates the shield image to show the modified holes from
    // player/enemy bullets
    shield.texture.update(
    shield.image);

    //unsigned int pixelsLeft = 0;

    //for (unsigned int x = 0;
       // x < shield.image.getSize().x;
        //x++)
   // {
       // for (unsigned int y = 0;
         //   y < shield.image.getSize().y;
         //   y++)
       // {
            //if (shield.image
            //    .getPixel(x, y).a > 0)
           // {
           //     pixelsLeft++;
          //  }
       // }
   // }

    //if (pixelsLeft < 100)
   // {
        //shield.alive = false;
   // }
// applies edited texture after destruction
    shield.sprite.setTexture(
        shield.texture);
}
// Checks if the pixels in the shield are still present or not
// Allows player and enemy bullets to actual pass through
// instead of just creating visual damage from DamageShield
bool IsShieldPixelSolid(
    Shield& shield,
    Vector2f worldPos)
{
    FloatRect bounds =
        shield.sprite.getGlobalBounds();

    int localX =
        (int)(worldPos.x - bounds.left);

    int localY =
        (int)(worldPos.y - bounds.top);

    if (localX < 0 ||
        localY < 0 ||
        localX >= (int)shield.image.getSize().x ||
        localY >= (int)shield.image.getSize().y)
    {
        return false;
    }

    return shield.image
        .getPixel(localX, localY)
        .a > 0;
}

int main()
{
    // Creates game window and resolution and title
    RenderWindow window(VideoMode(800, 600), "Space Invaders");
    // Initializes random seeding which prevents
    // the same sequences each time at startup
    // used for randomizing bullet selection and ufo points
    srand(time(nullptr));
    // creates physics world with no gravity
    World world(Vector2f(0, 0));
    // tracks score and high score
    int score(0);
    int highScore = 0;
    //loads the saved highscore into game on start
    ifstream inFile("highscore.txt");

    if (inFile)
    {
        inFile >> highScore;
    }

    // controls the direction the aliens move 1.0f for right -1.0f for left
    float alienDirection = 1.0f;
    // controls the alien's speed
    float alienSpeed = 0.05f;
    // tracks if game is over or not
    bool gameOver = false;
    // tracks lives
    int lives = 3;

    // Unused sets up sound for balloons popping replace with space invaders sfx later
    SoundBuffer popBuffer;
    if (!popBuffer.loadFromFile("balloonpop.ogg")) {
        cout << "coul not load balloonpop.ogg" << endl;
        exit(5);
    }
    Sound popSound;
    popSound.setBuffer(popBuffer);

\
    // Sets up the Cannon in game reuses balloon buster code
    // so it's referred to as crossBow
    // May change this for name parity but it works fine for now
    // Both of them use PhysicsSprite as leftover from
    // balloon buster may change to Sprite to make them more
    // cohesive with the rest of the game sprites
    PhysicsSprite& crossBow = *new PhysicsSprite();
    Texture cbowTex;
    LoadTex(cbowTex, "images/crossbow.png");
    crossBow.setTexture(cbowTex);
    Vector2f sz = crossBow.getSize();
    crossBow.setCenter(Vector2f(400,
        600 - (sz.y / 2)));
    // Sets up the bullets for the cannon reuses balloon buster
    // code like the crossbow may rename it
    PhysicsSprite arrow;
    Texture arrowTex;
    LoadTex(arrowTex, "images/arrow.png");
    arrow.setTexture(arrowTex);
    bool drawingArrow(false);
    // Sets up charge shot status and timing
    // tracks if SHIFT is held or not
    bool chargingShot = false;
    int chargeTime = 0;
    bool chargedShot = false;
    // Represents the three different projectiles that can be on 
    // screen at the same time just like the original game
    PhysicsSprite alienBullet1;
    PhysicsSprite alienBullet2;
    PhysicsSprite alienBullet3;
    // tracks if each bullet exists
    bool bullet1Active = false;
    bool bullet2Active = false;
    bool bullet3Active = false;
    // Sets up the ufo similar to the Cannon and Bullets
    Sprite ufo;
    Texture ufoTex;
    LoadTex(ufoTex, "images/ufo.png");
    ufo.setTexture(ufoTex);
    ufo.setPosition(
        Vector2f(-80, 40));
    // stores which shot type a bullet is using
    // each defaults to the rolling shot
    ShotType bullet1Type = Rolling;
    ShotType bullet2Type = Rolling;
    ShotType bullet3Type = Rolling;
    // stores images for the three shot types
    Texture rollingTex;
    Texture plungerTex;
    Texture squiggleTex;
    // loads the shot type visuals from images
    LoadTex(rollingTex, "images/rolling.png");
    LoadTex(plungerTex, "images/plunger.png");
    LoadTex(squiggleTex, "images/squiggle.png");
    // Hides the bullets off screen
    alienBullet1.setCenter(Vector2f(-100, -100));
    alienBullet2.setCenter(Vector2f(-100, -100));
    alienBullet3.setCenter(Vector2f(-100, -100));
    // time since alien last fired
    int alienShootTimer = 0;
    // is the UFO on screen or not
    bool ufoActive = false;
    // measures the time til next UFO appearance
    int ufoTimer = 0;
    // stores how many points UFO is worth
    // initially is 300 but changes when a UFO has spawned
    int ufoPoints = 300;

    // the table of possible ufo scores the randomization pulls from
    // simplifies the logic the original game had based on 
    // bullets shot into closer to true randomization
    int possibleScores[4] =
    {
        50,
        100,
        150,
        300
    };
    // stores horizontal fire point
    // important allows the player shots to travel upward
    // instead of following the player cannon/crossbow
    float shotX = 0;
    //PhysicsRectangle top;
    //top.setSize(Vector2f(800, 10));
    //top.setCenter(Vector2f(400, 5));
    //top.setStatic(true);
    //world.AddPhysicsBody(top);

    //PhysicsRectangle left;
    //left.setSize(Vector2f(10, 600));
    //left.setCenter(Vector2f(5, 300));
    //left.setStatic(true);
    //world.AddPhysicsBody(left);

    //PhysicsRectangle right;
    //right.setSize(Vector2f(10, 600));
    //right.setCenter(Vector2f(795, 300));
    //right.setStatic(true);
    //world.AddPhysicsBody(right);

    PhysicsShapeList<Alien> aliens;

    vector<Shield> shields(4);

// Textures for Row 1 (Tex1) Row 2 & 3 (Tex2) and Row 4 & 5 (Tex3)
    Texture alienTex1;
    Texture alienTex2;
    Texture alienTex3;
    // Loads images for textures of aliens
    LoadTex(alienTex1, "images/alien1.png");
    LoadTex(alienTex2, "images/alien2.png");
    LoadTex(alienTex3, "images/alien3.png");
    // Creates the 4 shields and loads and creates textures and images
    for (int i = 0; i < 4; i++)
    {
        shields[i].image.loadFromFile(
            "images/shield.png");

        shields[i].texture.loadFromImage(
            shields[i].image);
        // testing: for checking the size of the images
        // for the shields
        cout
            << shields[i].image.getSize().x
            << " x "
            << shields[i].image.getSize().y
            << endl;
        shields[i].sprite.setTexture(
            shields[i].texture);

        shields[i].sprite.setPosition(
            100 + i * 175,
            450);
    }

// This section creates the aliens formation modifying numbers
// next to "row <" and "col <" allows them to be modified
// Because of how the aliens horizontal movement works there
// is an upper limit to how many can be in a column
// and the rows are limited due to higher numbers causing an
// immediate hit detection at the bottom screenleading to a game over
// Row 1 : 30 Points
// Row 2-3 : 20 Points
// Row 4-5 : 10 Points
// These point requirement can be freely modified by changing
// alien.points and what rows feature what alien can be modified
// by changing the if condition
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 11; col++)
        {
            Alien& alien = aliens.Create();

            float x = 80 + col * 45;
            float y = 160 + row * 35;

            alien.setCenter(Vector2f(x, y));

            if (row == 0)
            {
                alien.setTexture(alienTex1);
                alien.points = 30;
            }
            else if (row <= 2)
            {
                alien.setTexture(alienTex2);
                alien.points = 20;
            }
            else
            {
                alien.setTexture(alienTex3);
                alien.points = 10;
            }
            // world.AddPhysicsBody(alien);

           
        }

    }




   
// Error pop-up for if the font fails to load
    Font fnt;
    if (!fnt.loadFromFile("arial.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    Time currentTime(lastTime);

// Main game loop skeleton is similar to Balloon Buster
// This section handles:
// Player Input, UFO Movement, Updating Projectiles, Shield Collision
// Alien Movement,Conditions for Win/loss, and Rendering
    while (window.isOpen()) {
        Event event;
        // checks if window is closed
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
        }
        // calculates how much time has passed
        currentTime = clock.getElapsedTime();
        Time deltaTime = currentTime - lastTime;
        long deltaMS = deltaTime.asMilliseconds();
        if (deltaMS > 9) {

            lastTime = currentTime;
            // alien shoottimer used for calculating
            // how long since last alien shot
            alienShootTimer += deltaMS;
            //world.UpdatePhysics(deltaMS);
            // works similar to alienShootTimer but for UFO
            ufoTimer += deltaMS;
            // Spawns the Bonus UFO after a certain number of
            // seconds have elasped
            if (!ufoActive &&
                ufoTimer > 10000) // How long it takes to appear can be modified here

            {
                ufoTimer = 0;

                ufoActive = true;
                // randomly awards points based off prior bonus points table
                ufoPoints =
                    possibleScores[
                        rand() % 4];
                // where the ufo starts when it spawns
                ufo.setPosition(
                    Vector2f(-80, 40));
            }

            // prevents movement when charging shot
            if (!chargingShot)
            {
                MoveCrossbow(crossBow, deltaMS);
            }

            if (ufoActive)
            {
                // testing UFO position for debugging
                cout << "UFO X = "
                    << ufo.getPosition().x
                    << " Y = "
                    << ufo.getPosition().y
                    << endl;
                Vector2f pos =
                    ufo.getPosition();
                // moves ufo right across the screen and a certain
                // speed

                pos.x +=
                    0.15f * deltaMS;

                ufo.setPosition(pos);
                // if past a certain distance the ufo is no longer
                // active
                if (pos.x > 850)
                {
                    ufoActive = false;
                }
            }

            // player projectile system
            if (drawingArrow)
            {
                Vector2f arrowPos = arrow.getCenter();
                
                arrowPos.x = shotX; // keeps shot straight
                arrowPos.y -= 0.6f * deltaMS; // moves shot upward
                
                arrow.setCenter(arrowPos);
                // removes 
                if (arrowPos.y < 0)
                {
                    drawingArrow = false;
                }
            }
            // Allows Player Projectiles to hit the shield's pixels
            for (Shield& shield : shields)
            {
                if (drawingArrow &&

                    shield.sprite.getGlobalBounds()

                    .intersects(

                        arrow.getGlobalBounds()) &&

                    IsShieldPixelSolid( // verifies if pixels remain

                        shield,

                        arrow.getCenter()))
                {
                    //  for debugging shield hits
                    cout << "Shield hit!" << endl;
                    FloatRect shieldBounds =
                        shield.sprite.getGlobalBounds();

                    int localX =
                        (int)(arrow.getCenter().x -
                            shieldBounds.left);

                    int localY =
                        (int)(arrow.getCenter().y -
                            shieldBounds.top);
                    // creates holes determines radius
                    DamageShield(
                        shield,
                        localX,
                        localY,
                        14);
                    // destroys bullet on impact
                    drawingArrow = false;
                }
            }

            // checks if player bullet and alien bullet
            // intersects and destroys both
            if (drawingArrow &&
                bullet1Active &&
                arrow.getGlobalBounds().intersects(
                    alienBullet1.getGlobalBounds()))
            {
                drawingArrow = false;

                bullet1Active = false;

                alienBullet1.setCenter(
                    Vector2f(-100, -100));
            }

            if (drawingArrow &&
                bullet2Active &&
                arrow.getGlobalBounds().intersects(
                    alienBullet2.getGlobalBounds()))
            {
                drawingArrow = false;

                bullet2Active = false;

                alienBullet2.setCenter(
                    Vector2f(-100, -100));
            }

            if (drawingArrow &&
                bullet3Active &&
                arrow.getGlobalBounds().intersects(
                    alienBullet3.getGlobalBounds()))
            {
                drawingArrow = false;

                bullet3Active = false;

                alienBullet3.setCenter(
                    Vector2f(-100, -100));
            }
           
            // Alien Projecticle System for all 3 possible bullets they all follow the same
            // patterns
            // They determine the shot type Rolling,Plunger, Squiggly
            // Assigns the textures
 
            // Bullet 1 Projectile System (again pattern applies to all 3

            if (bullet1Active)
            {
                Vector2f bulletPos =
                    alienBullet1.getCenter();
                // if specific bullet type use a specific speed
                // and texture
                if (bullet1Type == Rolling)
                {
                    alienBullet1.setTexture(
                        rollingTex);

                    bulletPos.y +=
                        0.30f * deltaMS;
                }
                else if (bullet1Type == Plunger)
                {
                    alienBullet1.setTexture(
                        plungerTex);

                    bulletPos.y +=
                        0.50f * deltaMS;
                }
                else
                {
                    alienBullet1.setTexture(
                        squiggleTex);

                    bulletPos.y +=
                        0.25f * deltaMS;
                }

                alienBullet1.setCenter(
                    bulletPos);

                // handles the shield collision
                for (Shield& shield : shields)
                {
                    if (bullet1Active &&

                        shield.sprite

                        .getGlobalBounds()

                        .intersects(

                            alienBullet1

                            .getGlobalBounds()) &&

                        IsShieldPixelSolid(

                            shield,

                            alienBullet1.getCenter()))
                    {
                        FloatRect shieldBounds =
                            shield.sprite.getGlobalBounds();

                        int localX =
                            (int)(alienBullet1.getCenter().x -
                                shieldBounds.left);

                        int localY =
                            (int)(alienBullet1.getCenter().y -
                                shieldBounds.top);

                        DamageShield(
                            shield,
                            localX,
                            localY,
                            14);
                        // once off screen remove
                        bullet1Active = false;

                        alienBullet1.setCenter(
                            Vector2f(-100, -100));
                    }
                }




            }

            // Bullet 2 Projectile System

            if (bullet2Active)
            {
                Vector2f bulletPos =
                    alienBullet2.getCenter();

                if (bullet2Type == Rolling)
                {
                    alienBullet2.setTexture(
                        rollingTex);

                    bulletPos.y +=
                        0.30f * deltaMS;
                }
                else if (bullet2Type == Plunger)
                {
                    alienBullet2.setTexture(
                        plungerTex);

                    bulletPos.y +=
                        0.50f * deltaMS;
                }
                else
                {
                    alienBullet2.setTexture(
                        squiggleTex);

                    bulletPos.y +=
                        0.25f * deltaMS;
                }

                alienBullet2.setCenter(
                    bulletPos);

                if (bulletPos.y > 600)
                {
                    bullet2Active = false;

                    alienBullet2.setCenter(
                        Vector2f(-100, -100));
                }
            }

            for (Shield& shield : shields)
            {
                if (bullet2Active &&
                    shield.sprite
                    .getGlobalBounds()
                    .intersects(
                        alienBullet2
                        .getGlobalBounds()) &&
                    IsShieldPixelSolid(
                        shield,
                        alienBullet2.getCenter()))
                {
                    FloatRect shieldBounds =
                        shield.sprite.getGlobalBounds();

                    int localX =
                        (int)(alienBullet2.getCenter().x -
                            shieldBounds.left);

                    int localY =
                        (int)(alienBullet2.getCenter().y -
                            shieldBounds.top);

                    DamageShield(
                        shield,
                        localX,
                        localY,
                        14);



                    bullet2Active = false;

                    alienBullet2.setCenter(
                        Vector2f(-100, -100));
                }
            }
            // Bullet 3 Projectile System

            if (bullet3Active)
            {
                Vector2f bulletPos =
                    alienBullet3.getCenter();

                if (bullet3Type == Rolling)
                {
                    alienBullet3.setTexture(
                        rollingTex);

                    bulletPos.y +=
                        0.30f * deltaMS;
                }
                else if (bullet3Type == Plunger)
                {
                    alienBullet3.setTexture(
                        plungerTex);

                    bulletPos.y +=
                        0.50f * deltaMS;
                }
                else
                {
                    alienBullet3.setTexture(
                        squiggleTex);

                    bulletPos.y +=
                        0.25f * deltaMS;
                }

                alienBullet3.setCenter(
                    bulletPos);

                if (bulletPos.y > 600)
                {
                    bullet3Active = false;

                    alienBullet3.setCenter(
                        Vector2f(-100, -100));
                }
            }

            for (Shield& shield : shields)
            {
                if (bullet3Active &&
                    shield.sprite
                    .getGlobalBounds()
                    .intersects(
                        alienBullet3
                        .getGlobalBounds()) &&
                    IsShieldPixelSolid(
                        shield,
                        alienBullet3.getCenter()))
                {
                    FloatRect shieldBounds =
                        shield.sprite.getGlobalBounds();

                    int localX =
                        (int)(alienBullet3.getCenter().x -
                            shieldBounds.left);

                    int localY =
                        (int)(alienBullet3.getCenter().y -
                            shieldBounds.top);

                    DamageShield(
                        shield,
                        localX,
                        localY,
                        14);



                    bullet3Active = false;

                    alienBullet3.setCenter(
                        Vector2f(-100, -100));
                }
            }

            // Every set time (750ms) count the aliens remaining
            if (alienShootTimer > 750)
            {
                alienShootTimer = 0;

                int aliensRemaining = 0;

                

                for (Alien& alien : aliens)
                {
                    aliensRemaining++;
                }
                // prevents alien shots from occuring if no more aliens are left on screen
                if (aliensRemaining > 0)
                {
                    int randomAlien =
                        rand() % aliensRemaining; 

                    int currentIndex = 0;
                    // picks random alien and shoots a random 
                    // shot type to shoot from it
                    for (Alien& alien : aliens)
                    {
                        if (currentIndex == randomAlien)
                        {
                            if (!bullet1Active)
                            {
                                alienBullet1.setCenter(
                                    alien.getCenter());

                                bullet1Type =
                                    static_cast<ShotType>(
                                        rand() % 3);

                                bullet1Active = true;
                            }
                            else if (!bullet2Active)
                            {
                                alienBullet2.setCenter(
                                    alien.getCenter());

                                bullet2Type =
                                    static_cast<ShotType>(
                                        rand() % 3);

                                bullet2Active = true;
                            }
                            else if (!bullet3Active)
                            {
                                alienBullet3.setCenter(
                                    alien.getCenter());

                                bullet3Type =
                                    static_cast<ShotType>(
                                        rand() % 3);

                                bullet3Active = true;
                            }

                            break;
                        }

                        currentIndex++;
                    }
                }
            }
            // When a player shot intersects the UFO
            // Awards player a random number of bonus points
            // removes ufo from game world
            if (drawingArrow &&
                ufoActive &&
                arrow.getGlobalBounds()
                .intersects(
                    ufo.getGlobalBounds()))
            {
                score += ufoPoints;

                drawingArrow = false;

                ufoActive = false;
            }


            for (Alien& alien : aliens)
            {
                // checks if player bullets have hit an enemy
                if (drawingArrow &&
                    alien.getGlobalBounds().intersects(
                        arrow.getGlobalBounds()))
                {
                    // if the shot is not a charge shot
                    // award points and queue a remove for DoRemovals
                    if (!chargedShot)
                    {
                        score += alien.points;

                        aliens.QueueRemove(alien);
                    }
                    // the chargeshot logic
                    else
                    {
                        // saves where the charge shot impacted
                        Vector2f impactPos = alien.getCenter();
                        
                        // creates an empty container
                        // for the aliens that will be removed
                        vector<Alien*> aliensToRemove;
                        // loops through the aliens calculating
                        // horizontal and vertical distance
                        for (Alien& aoeAlien : aliens)
                        {
                            float dx =
                                aoeAlien.getCenter().x -
                                impactPos.x;

                            float dy =
                                aoeAlien.getCenter().y -
                                impactPos.y;

                            float distance =
                                sqrt(dx * dx + dy * dy); // distance formula
                            // an alien within a 70 pixle distance is destroyed
                            // by the area of effect damage
                            if (distance <= 70)
                            {
                                aliensToRemove.push_back(&aoeAlien); // add aliens to be removed
                            }
                        }
                        // loops through all those aliens removed
                        // and awards the respective score of each

                        for (Alien* deadAlien : aliensToRemove)
                        {
                            score += deadAlien->points;

                            aliens.QueueRemove(*deadAlien);
                        }
                    }
                    // resets charge shot and removes arrow from gamespace
                    chargedShot = false;
                    drawingArrow = false;
                    // exits loop
                    break;
                }
            }
            // sets up remaining aliens integer
            int aliensRemaining = 0;
            // counts how many aliens are still remaining
            for (Alien& alien : aliens)
            {
                aliensRemaining++;
            }
            // controls alien speeds based on how many are left
            // the point it which each speed occurs and the speeds
            // can be freely modified
            if (aliensRemaining > 40)
                alienSpeed = 0.025f;
            else if (aliensRemaining > 25)
                alienSpeed = 0.04f;
            else if (aliensRemaining > 10)
                alienSpeed = 0.06f;
            else if (aliensRemaining > 3)
                alienSpeed = 0.10f;
            else
                alienSpeed = 0.18f;
            // values determine if the formation of aliens
            // has hit the screen
            bool hitEdge = false;
            // these values can be updated if necessary
            float minX = 10000;
            float maxX = 0;
            // moves all aliens left to right and vice versa
            // after hitting an edge
 
            for (Alien& alien : aliens)
            {
                Vector2f pos = alien.getCenter();

                pos.x += alienDirection * alienSpeed * deltaMS;

                alien.setCenter(pos);

                if (pos.x < minX)
                    minX = pos.x;

                if (pos.x > maxX)
                    maxX = pos.x;
            }
            // for debugging
            cout << "minX=" << minX
                << " maxX=" << maxX
                << endl;
            // if the formation is at those two X points (right and left edge)
            // hitEdge becomes true
            if (maxX >= 760 || minX <= 40)
            {
                hitEdge = true;
            }
            
            if (hitEdge)
            {
                // edge hitting debugging
                cout << "EDGE HIT" << endl;
                // reverses the direction the aliens go
                alienDirection *= -1;
                // drops the formation down on the y-axis
                for (Alien& alien : aliens)
                {
                    Vector2f pos = alien.getCenter();

                    pos.y += 20;

                    pos.x += alienDirection * 15;

                    alien.setCenter(pos);
                }
            }
            // checksif the aliens reach the player 
            // to set a gameOver to true
            for (Alien& alien : aliens)
            {
                // if the aliens reach that place (30 points before player) the y-axis the game is over
                if (alien.getCenter().y >= crossBow.getCenter().y - 30)
                {
                    gameOver = true;
                    break; 
                }
            }

            // prints game over in console
            // and closes the window if the game is over
            if (gameOver)
            {
                cout << "GAME OVER" << endl;
                window.close();
            }
            // if lives equal 0 the same game over condition plays
            if (lives <= 0)
            {
                cout << "GAME OVER" << endl;
                window.close();
            }
            // if the player presses space create a bullet at a certain
            // place above the player
            if (Keyboard::isKeyPressed(Keyboard::Space) &&
                !drawingArrow)
            {
                Vector2f pos = crossBow.getCenter();

                pos.y -= 30;

                shotX = pos.x;

                arrow.setCenter(pos);

                drawingArrow = true;

                // checks if the shot was held for the desired 
                // amount of time if true the next shot is a 
                // charged shot
                chargedShot = (chargeTime >= 2000);


                cout << "Charged Shot = "
                    << chargedShot
                    << endl;
                // resets recharge time
                chargeTime = 0;
            }
            // If SHIFT is held 
            if (Keyboard::isKeyPressed(Keyboard::LShift))
            {

                chargingShot = true; // charging shot status is true
                chargeTime += deltaMS; // adds elapsed time to charge time
            }
            // if shift is released by the player
            else
            {
                chargingShot = false;
            }

            // updates highscore if it score exceeds highscore and writes the highscore
            // to a txt document so it saves the highscore the highscore for the next
            // time the player plays
            if (score > highScore)
            {
                highScore = score;

                ofstream outFile(
                    "highscore.txt");

                outFile << highScore;
            }

            // clears previous before next
            window.clear();

            // these all draw the images on screen if they are active
            if (ufoActive)
            {
                window.draw(ufo);
            }

            if (drawingArrow) {
                window.draw(arrow);
            }

            if (bullet1Active)
            {
                window.draw(alienBullet1);
            }

            if (bullet2Active)
            {
                window.draw(alienBullet2);
            }

            if (bullet3Active)
            {
                window.draw(alienBullet3);
            }
            // if arrow of screen remove it
            if (drawingArrow)
            {
                if (arrow.getCenter().y < 0)
                {
                    drawingArrow = false;
                }
            }
            // theese bullet#active check if the alien bullets
            // hit the player cannon if they have it removes 1
            // life from the life counter
         
            if (bullet1Active &&
                alienBullet1.getGlobalBounds()
                .intersects(
                    crossBow.getGlobalBounds()))
            {
                lives--;

                bullet1Active = false;

                alienBullet1.setCenter(
                    Vector2f(-100, -100));
            }

            if (bullet2Active &&
                alienBullet2.getGlobalBounds()
                .intersects(
                    crossBow.getGlobalBounds()))
            {
                lives--;

                bullet2Active = false;

                alienBullet2.setCenter(
                    Vector2f(-100, -100));
            }

            if (bullet3Active &&
                alienBullet3.getGlobalBounds()
                .intersects(
                    crossBow.getGlobalBounds()))
            {
                lives--;

                bullet3Active = false;

                alienBullet3.setCenter(
                    Vector2f(-100, -100));
            }


            if (drawingArrow)
            {
                if (arrow.getCenter().y > 580)
                {
                    drawingArrow = false;
                }
            }
            // displays in text if the player is "charging" 
            if (chargingShot)
            {
                Text chargeText;

                chargeText.setFont(fnt);

                if (chargeTime < 2000)
                    chargeText.setString("Charging...");
                else
                    // once chargetime has been reached the text now
                    // displays that it is charged!
                    chargeText.setString("CHARGED!");

                chargeText.setPosition(300, 550);

                window.draw(chargeText);
            }
            // removes the destroyed aliens queued with QueueRemove
            aliens.DoRemovals();
            
            // Draws the living shields
            for (Shield& shield : shields)
            {
                if (shield.alive)
                {
                    window.draw(
                        shield.sprite);
                }
            }
            // draws the aliens that are alive
            for (Alien& alien : aliens)
            {
                window.draw(alien);
            }
            // draws the player, score, high score, and lives
            window.draw(crossBow);
            Text scoreText;
            scoreText.setString(to_string(score));
            scoreText.setFont(fnt);
            window.draw(scoreText);

            Text highScoreText;

            highScoreText.setFont(fnt);

            highScoreText.setString(
                "HI: " + to_string(highScore));

            highScoreText.setPosition(
                300, 0);

            window.draw(highScoreText);

            Text livesText;

            livesText.setFont(fnt);

            livesText.setString(
                "Lives: " + to_string(lives));

            livesText.setPosition(700, 0);

            window.draw(livesText);

            //world.VisualizeAllBounds(window);

            window.display();

        }
    }
    window.display(); // this is needed to see the last frame

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to Fil
