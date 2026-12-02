// BalloonBuster.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// Final Project for CGT 215 recreates Space Invaders in C++ with a new charge shot feature
// Utilizes code from the BalloonBuster project provided in the class Brightspace

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>

using namespace std;
using namespace sf;
using namespace sfp;

const float KB_SPEED = 0.2;

void LoadTex(Texture& tex, string filename) {
    if (!tex.loadFromFile(filename)) {
        cout << "Could not load " << filename << endl;
    }
}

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

Vector2f GetTextSize(Text text) {
    FloatRect r = text.getGlobalBounds();
    return Vector2f(r.width, r.height);
}

class Alien : public PhysicsSprite {
public:
    int points;

};

class Shield
{
public:

    Image image;

    Texture texture;

    Sprite sprite;

    bool alive = true;
};

enum ShotType
{
    Rolling,
    Plunger,
    Squiggly
};

void DamageShield(
    Shield& shield,
    int hitX,
    int hitY,
    int radius)

{
    for (int x = -radius;
        x <= radius;
        x++)
    {
        for (int y = -radius;
            y <= radius;
            y++)
        {
            if (x * x + y * y <=
                radius * radius)
            {
                int px = hitX + x;
                int py = hitY + y;

                if (px >= 0 &&
                    py >= 0 &&
                    px < (int)shield.image.getSize().x &&
                    py < (int)shield.image.getSize().y)
                {
                    shield.image.setPixel(
                        px,
                        py,
                        Color::Transparent);
                }
            }
        }
    }


    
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

    shield.sprite.setTexture(
        shield.texture);
}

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

    RenderWindow window(VideoMode(800, 600), "Balloon Buster");
    srand(time(nullptr));
    World world(Vector2f(0, 0));
    int score(0);
    int highScore = 0;
    float alienDirection = 1.0f;
    float alienSpeed = 0.05f;
    bool gameOver = false;

    int lives = 3;
    SoundBuffer popBuffer;
    if (!popBuffer.loadFromFile("balloonpop.ogg")) {
        cout << "coul not load balloonpop.ogg" << endl;
        exit(5);
    }
    Sound popSound;
    popSound.setBuffer(popBuffer);

\
    // Creates Alien class

    PhysicsSprite& crossBow = *new PhysicsSprite();
    Texture cbowTex;
    LoadTex(cbowTex, "images/crossbow.png");
    crossBow.setTexture(cbowTex);
    Vector2f sz = crossBow.getSize();
    crossBow.setCenter(Vector2f(400,
        600 - (sz.y / 2)));

    PhysicsSprite arrow;
    Texture arrowTex;
    LoadTex(arrowTex, "images/arrow.png");
    arrow.setTexture(arrowTex);
    bool drawingArrow(false);
    bool chargingShot = false;
    int chargeTime = 0;
    bool chargedShot = false;
    PhysicsSprite alienBullet1;
    PhysicsSprite alienBullet2;
    PhysicsSprite alienBullet3;
    bool bullet1Active = false;
    bool bullet2Active = false;
    bool bullet3Active = false;

    Sprite ufo;

    Texture ufoTex;

    LoadTex(ufoTex, "images/ufo.png");

    ufo.setTexture(ufoTex);

    ufo.setPosition(
        Vector2f(-80, 40));

    ShotType bullet1Type = Rolling;
    ShotType bullet2Type = Rolling;
    ShotType bullet3Type = Rolling;
    Texture rollingTex;
    Texture plungerTex;
    Texture squiggleTex;

    LoadTex(rollingTex, "images/rolling.png");
    LoadTex(plungerTex, "images/plunger.png");
    LoadTex(squiggleTex, "images/squiggle.png");

    alienBullet1.setCenter(Vector2f(-100, -100));
    alienBullet2.setCenter(Vector2f(-100, -100));
    alienBullet3.setCenter(Vector2f(-100, -100));

    int alienShootTimer = 0;

    bool ufoActive = false;

    int ufoTimer = 0;

    int ufoPoints = 300;


    int possibleScores[4] =
    {
        50,
        100,
        150,
        300
    };

    float squiggleTimer = 0;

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
    LoadTex(alienTex1, "images/alien1.png");
    LoadTex(alienTex2, "images/alien2.png");
    LoadTex(alienTex3, "images/alien3.png");

    for (int i = 0; i < 4; i++)
    {
        shields[i].image.loadFromFile(
            "images/shield.png");

        shields[i].texture.loadFromImage(
            shields[i].image);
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

// Sets the alien r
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




   

    Font fnt;
    if (!fnt.loadFromFile("arial.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    Time currentTime(lastTime);

    while (window.isOpen()) {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
        }
        currentTime = clock.getElapsedTime();
        Time deltaTime = currentTime - lastTime;
        long deltaMS = deltaTime.asMilliseconds();
        if (deltaMS > 9) {

            lastTime = currentTime;

            alienShootTimer += deltaMS;
            //world.UpdatePhysics(deltaMS);

            ufoTimer += deltaMS;

            if (!ufoActive &&
                ufoTimer > 10000)
            {
                ufoTimer = 0;

                ufoActive = true;

                ufoPoints =
                    possibleScores[
                        rand() % 4];

                ufo.setPosition(
                    Vector2f(-80, 40));
            }


            if (!chargingShot)
            {
                MoveCrossbow(crossBow, deltaMS);
            }

            if (ufoActive)
            {
                cout << "UFO X = "
                    << ufo.getPosition().x
                    << " Y = "
                    << ufo.getPosition().y
                    << endl;
                Vector2f pos =
                    ufo.getPosition();

                pos.x +=
                    0.15f * deltaMS;

                ufo.setPosition(pos);

                if (pos.x > 850)
                {
                    ufoActive = false;
                }
            }


            if (drawingArrow)
            {
                Vector2f arrowPos = arrow.getCenter();

                arrowPos.x = shotX;
                arrowPos.y -= 0.6f * deltaMS;

                arrow.setCenter(arrowPos);

                if (arrowPos.y < 0)
                {
                    drawingArrow = false;
                }
            }

            for (Shield& shield : shields)
            {
                if (drawingArrow &&

                    shield.sprite.getGlobalBounds()

                    .intersects(

                        arrow.getGlobalBounds()) &&

                    IsShieldPixelSolid(

                        shield,

                        arrow.getCenter()))
                {
                    cout << "Shield hit!" << endl;
                    FloatRect shieldBounds =
                        shield.sprite.getGlobalBounds();

                    int localX =
                        (int)(arrow.getCenter().x -
                            shieldBounds.left);

                    int localY =
                        (int)(arrow.getCenter().y -
                            shieldBounds.top);

                    DamageShield(
                        shield,
                        localX,
                        localY,
                        14);

                    drawingArrow = false;
                }
            }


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
           

            // Bullet 1

            if (bullet1Active)
            {
                Vector2f bulletPos =
                    alienBullet1.getCenter();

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

                        bullet1Active = false;

                        alienBullet1.setCenter(
                            Vector2f(-100, -100));
                    }
                }



                if (bulletPos.y > 600)
                {
                    bullet1Active = false;

                    alienBullet1.setCenter(
                        Vector2f(-100, -100));
                }
            }

            // Bullet 2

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
            // Bullet 3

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


            if (alienShootTimer > 750)
            {
                alienShootTimer = 0;

                int aliensRemaining = 0;

                

                for (Alien& alien : aliens)
                {
                    aliensRemaining++;
                }

                if (aliensRemaining > 0)
                {
                    int randomAlien =
                        rand() % aliensRemaining;

                    int currentIndex = 0;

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
                if (drawingArrow &&
                    alien.getGlobalBounds().intersects(
                        arrow.getGlobalBounds()))
                {
                    if (!chargedShot)
                    {
                        score += alien.points;

                        aliens.QueueRemove(alien);
                    }
                    else
                    {
                        Vector2f impactPos = alien.getCenter();

                        vector<Alien*> aliensToRemove;

                        for (Alien& aoeAlien : aliens)
                        {
                            float dx =
                                aoeAlien.getCenter().x -
                                impactPos.x;

                            float dy =
                                aoeAlien.getCenter().y -
                                impactPos.y;

                            float distance =
                                sqrt(dx * dx + dy * dy);

                            if (distance <= 70)
                            {
                                aliensToRemove.push_back(&aoeAlien);
                            }
                        }

                        for (Alien* deadAlien : aliensToRemove)
                        {
                            score += deadAlien->points;

                            aliens.QueueRemove(*deadAlien);
                        }
                    }
                    chargedShot = false;
                    drawingArrow = false;

                    break;
                }
            }
            // Changes the speed of the Aliens movement related to how many are left like the original game
            int aliensRemaining = 0;

            for (Alien& alien : aliens)
            {
                aliensRemaining++;
            }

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
            bool hitEdge = false;
            float minX = 10000;
            float maxX = 0;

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

            cout << "minX=" << minX
                << " maxX=" << maxX
                << endl;

            if (maxX >= 760 || minX <= 40)
            {
                hitEdge = true;
            }

            if (hitEdge)
            {
                cout << "EDGE HIT" << endl;
                alienDirection *= -1;

                for (Alien& alien : aliens)
                {
                    Vector2f pos = alien.getCenter();

                    pos.y += 20;

                    pos.x += alienDirection * 15;

                    alien.setCenter(pos);
                }
            }

            for (Alien& alien : aliens)
            {
                if (alien.getCenter().y >= crossBow.getCenter().y - 30)
                {
                    gameOver = true;
                    break;
                }
            }
            if (gameOver)
            {
                cout << "GAME OVER" << endl;
                window.close();
            }

            if (lives <= 0)
            {
                cout << "GAME OVER" << endl;
                window.close();
            }

            if (Keyboard::isKeyPressed(Keyboard::Space) &&
                !drawingArrow)
            {
                Vector2f pos = crossBow.getCenter();

                pos.y -= 30;

                shotX = pos.x;

                arrow.setCenter(pos);

                drawingArrow = true;

                // Stage 3
                chargedShot = (chargeTime >= 2000);


                cout << "Charged Shot = "
                    << chargedShot
                    << endl;

                chargeTime = 0;
            }
            // Testing Charge Shot
            if (Keyboard::isKeyPressed(Keyboard::LShift))
            {
                chargingShot = true;
                chargeTime += deltaMS;
            }
            else
            {
                chargingShot = false;
            }


            if (score > highScore)
            {
                highScore = score;
            }


            window.clear();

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

            if (drawingArrow)
            {
                if (arrow.getCenter().y < 0)
                {
                    drawingArrow = false;
                }
            }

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
            if (chargingShot)
            {
                Text chargeText;

                chargeText.setFont(fnt);

                if (chargeTime < 2000)
                    chargeText.setString("Charging...");
                else
                    chargeText.setString("CHARGED!");

                chargeText.setPosition(300, 550);

                window.draw(chargeText);
            }
            aliens.DoRemovals();
            

            for (Shield& shield : shields)
            {
                if (shield.alive)
                {
                    window.draw(
                        shield.sprite);
                }
            }

            for (Alien& alien : aliens)
            {
                window.draw(alien);
            }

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
