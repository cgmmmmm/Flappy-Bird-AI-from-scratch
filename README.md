# AI plays Flappy Bird

cuz i suck at flappy bird, but knowledgeable (larp)  
everything built completely from scratch with only required libraries

## Building the game

#### 1. Game environement
1. Render the environment
2. Draw some game icons (birb and pipes and idk see for urself in the game)
3. Stir fry everything together

#### 2. Gravity
1. Newton taught me some physics and i just put them into the game
2. Give the bird a vertical velocity
3. If bird flap, bird go up some vertical value

#### 3. Boundaries
1. Bird can go out of game FOV so just add some boundaries
2. Top boundary doesnt kill, but bottom does (the bird lowk has infinite stamina)

#### 4. Bird State
1. Bird has 3 states:
    * Falling
    * Flapping
    * Death
2. If bird touches pipes or out of bounds, bird die
3. Change the bird icon for each state

#### 5. Pipes
1. Draw 2 types of pipes
3. Generate the pipes as bird goes on the game
4. Set a combination of pipe placements and randomize the pipe placements during generation.
5. Manage pipe states with a vector, add generated pipes into vector and remove pipes from vector when it leaves the screen.
6. Stop generating pipes when bird die, all pipes stop moving.

#### 6. Collisions
1. At every frame check if bird touches pipe
2. Bird touch pipe = bird die, vertical velocity set to 0 so it doesnt fall after its death (im merciful)

#### 7. Score System
1. When pipe passes bird x-coordinate value, score is increased
2. Add a state to pipe to check if bird has passed or not, otherwise score will explode
3. Show the score

#### 8. Game reset
1. After bird is dead, prompt players to click space to reset the game
2. Upon game reset, reset all entities:
    * Score
    * Pipe vector
    * Bird position, state and vertical velocity

<br>

---

## Making the AI