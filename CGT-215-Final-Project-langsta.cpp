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
int main()
{
    RenderWindow window(VideoMode(800, 600), "Balloon Buster");
    srand(time(nullptr));
    World world(Vector2f(0, 0));
    int score(0);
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

    Music music;
    if (!music.openFromFile("circus.ogg")) {
        cout << "Failed to load circus.ogg ";
        exit(6);
    }
    music.play();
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
    PhysicsSprite alienBullet;
    Texture alienBulletTex;

    LoadTex(alienBulletTex, "images/alien2.png"); // temporary image

    alienBullet.setTexture(alienBulletTex);

    alienBullet.setCenter(Vector2f(400, 100));

    bool alienBulletActive = false;

    int alienShootTimer = 0;
   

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
// Textures for Row 1 (Tex1) Row 2 & 3 (Tex2) and Row 4 & 5 (Tex3)
    Texture alienTex1;
    Texture alienTex2;
    Texture alienTex3;
    LoadTex(alienTex1, "images/alien1.png");
    LoadTex(alienTex2, "images/alien2.png");
    LoadTex(alienTex3, "images/alien3.png");

// Sets the alien r
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 11; col++)
        {
            Alien& alien = aliens.Create();

            float x = 80 + col * 45;
            float y = 80 + row * 40;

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
            if (!chargingShot)
            {
                MoveCrossbow(crossBow, deltaMS);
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

            Vector2f bulletPos = alienBullet.getCenter();

            bulletPos.y += 0.3f * deltaMS;

            alienBullet.setCenter(bulletPos);

            if (alienShootTimer > 2000)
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
                            alienBullet.setCenter(
                                alien.getCenter());

                            break;
                        }

                        currentIndex++;
                    }
                }
            }

            if (bulletPos.y > 600)
            {
                alienBullet.setCenter(Vector2f(-100, -100));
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
                alienSpeed = 0.05f;
            else if (aliensRemaining > 25)
                alienSpeed = 0.08f;
            else if (aliensRemaining > 10)
                alienSpeed = 0.12f;
            else if (aliensRemaining > 3)
                alienSpeed = 0.20f;
            else
                alienSpeed = 0.35f;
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

            if (maxX >= 700 || minX <= 100)
            {
                hitEdge = true;
            }

            if (hitEdge)
            {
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




            window.clear();
            if (drawingArrow) {
                window.draw(arrow);
            }

            window.draw(alienBullet);

            if (drawingArrow)
            {
                if (arrow.getCenter().y < 0)
                {
                    drawingArrow = false;
                }
            }

            if (alienBullet.getGlobalBounds().intersects(
                crossBow.getGlobalBounds()))
            {
                lives--;

                cout << "Lives Remaining: "
                    << lives
                    << endl;

                alienBullet.setCenter(Vector2f(400, 100));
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
            
            for (Alien& alien : aliens) {
                window.draw(alien);
            }
            window.draw(crossBow);
            Text scoreText;
            scoreText.setString(to_string(score));
            scoreText.setFont(fnt);
            window.draw(scoreText);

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
