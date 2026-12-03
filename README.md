# CGT-215-Final-Project-langsta
THIS IS THE BETA VERSION MANY NON-GAMEPLAY FEATURES ARE NOT IMPLEMENTED BUT WILL BE FOR THE FINAL SUBMISSION SUCH AS:

SOUND EFFECTS

PLACEHOLDER SPRITE REPLACEMENTS

COLOR AND TEXTURE CHANGES FOR BULLETS TO MAKE THEM MORE UNIQUE

EXPLOSION EFFECTS AFTER DESTROYING ALIENS AND AFTER THE CANNON IS SHOT

LIFE SPRITES NEXT TO THE LIFE COUNTER

FREEZING THE GAME AFTER THE PLAYER LOSES A LIFE

REPLAY OPTION AFTER WINNING OR GAME OVER TO ALLOW THE HI-SCORE TO HAVE A PURPOSE

PROPER GAME OVER SCREEN INSTEAD OF CLOSING THE GAME

REFINING VALUES FOR A MORE POLISHED EXPERIENCE: SHOT, ALIEN SPEED, SHIELD DESTRUCTION, ETC>

This project used the balloonbuster code provided in class as a base and switched many functions away from SFPhysics as it presented many coding issues
This Program aims to create a clone of Space Invaders in C++ using SFML and SFPhysics consisting of the following:

5 rows of aliens with 11 columns
The 1st top row of aliens awards 30 points
The 2nd and 3rd rows award 20 points
The 4th and 5th award 10 points
For the respective rows mentioned, there are unique alien sprites for each, just like the original
The player controls a cannon that shoots projectiles which destroy the aliens to gain the points.
There is a UFO that appears every 5 seconds that starts from the left side of the screen and ends on the right side of the screen above the aliens.
Unlike the original game, where points are determined by how many shots the player has taken, in this game, when the UFO is shot, it instead just pulls from a table
including points [50,100,150,300] and randomly pulls one of those points to award.
There are three shot types: Plunger, Rolling, and Squiggly; they all have different and adjustable shot speeds
All of them can be destroyed by the player's shots
In the original, Squiggly had a chance to not be destroyed by a player shot based on how the pixels would overlap with each other to simulate that; in this version there is just a random chance that the player will be unsuccessful in counteracting it.
In the top left, the game keeps track of score, and on the top right it keeps track of how many lives the player has.
Shields can be destroyed by player and alien shots on a pixel basis, which can be refined in the code.
NEW FEATURE: Added A Charge Shot
When holding SHIFT, the player can charge their shot, which leaves them unable to move; after charging, the player can press SPACE to shoot. If it hits an alien,
it will cause an AOE effect that eliminates the other aliens. Scores for those aliens will still count too!


Controls 
Left Arrow (<) - Moves the "Cannon" to the left
Right Arrow (>) - Moves the "Cannon" to the left
SPACE - Shoots a shot which can destroy an alien or shield pixels.
Holding SHIFT - Charges up an AOE charge shot which can destroy a group of aliens
