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

This is literally my shower-chain-of-thought:

1. How do you build a machine that plays flappy bird when theres no "correct answer" in the game?

2. Here's another perspective: How do you achieve a high score in flappy bird?
    > You control a bird and make it fly through the pipes.

3. But how do you make it fly through the pipes?
    > Since the bird x position always stays the same, and only the pillar moves, we simply have to adjust the y position of the bird so that it fly through pipes. One by one.

4. But again, how do you know the exact y position so that the bird flies through pipes?
    > You won't know the exact y position, but you'll know the approximate y position. And the best y position to maintain will be the middle of the gap between the top pipe and the bottom pipe of the next incoming pipes.

5. So how do you make a machine learn to maintain the y position and adjust for the incoming pipes?
    > We will utilize the precision of a computer and make a neural network. Since there are only 2 classes of possible actions (Flap or dont flap), there will only be 2 output neurons. The output with the higher score will determine if the bird flaps or not. Now, say the middle of the gap is y, the distance of the bird with the gap is d. If d is positive, it means that the bird is higher the y, so we encourage the machine to not flap. If d is negative, it means that the bird is lower than y, so we encourage the machine to flap. As d approaches negative inf, the urgency in the flap is greater.

6. But how do we manually assign the correct weights and biases?
    > We don't, and this is where genetic algorithm comes in. We randomize the weights and biases and have some amount of birds play the game. When all birds die, we select the weights and biases of the top 5 birds, merge them, but also add a bit of randomness to the new generation of birds. And repeat this step over many generations, until eventually the birds get better and better.

7. What inputs should the neural network receive?
    > As mentioned in (5), there are some aspects that should determine whether the bird should flap or not. 
    > * The distance of the bird and the gap (dy)
    > * The vertical velocity of the bird (vertical_y)
    > * The distance of the bird and the next gap (dx)  
    >
    > dy tells the bird whether it should flap at this exact frame or not, vertical_y tells the bird whether it is flapping or falling, dx tells how the bird how hard it should flap (sense of urgency).

And that should conclude the structure of the neural network. The next step is to figure out what activation function should be used, how to select the crossover, how to reliably apply randomness to new generations (mutations), and how to evaluate the bird's performance (fitness function).

<br>

---

## Neural Network Design

### 0. Initialization

<p align="center">
  <img src="data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='800' height='600' viewBox='0 0 1200 900'><rect fill='none' x='0' y='0' width='1200' height='900' rx='20'/><g fill='none' stroke='%23F4D03F' stroke-width='2.5' stroke-linecap='round' opacity='0.55'><path d='M 190,230 L 555,115'/><path d='M 190,230 L 555,315'/><path d='M 190,230 L 555,515'/><path d='M 190,230 L 555,715'/><path d='M 190,450 L 555,115'/><path d='M 190,450 L 555,315'/><path d='M 190,450 L 555,515'/><path d='M 190,450 L 555,715'/><path d='M 190,670 L 555,115'/><path d='M 190,670 L 555,315'/><path d='M 190,670 L 555,515'/><path d='M 190,670 L 555,715'/></g><g fill='none' stroke='%23F4D03F' stroke-width='2.5' stroke-linecap='round' opacity='0.55'><path d='M 665,115 L 1000,340'/><path d='M 665,115 L 1000,560'/><path d='M 665,315 L 1000,340'/><path d='M 665,315 L 1000,560'/><path d='M 665,515 L 1000,340'/><path d='M 665,515 L 1000,560'/><path d='M 665,715 L 1000,340'/><path d='M 665,715 L 1000,560'/></g><g><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='150' cy='230' r='52'/><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='150' cy='450' r='52'/><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='150' cy='670' r='52'/><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='150' y='230' font-style='italic'>dy</text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='150' y='450' font-style='italic'>V</text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='150' y='670' font-style='italic'>dx</text></g><g><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='610' cy='115' r='55'/><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='610' cy='315' r='55'/><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='610' cy='515' r='55'/><circle fill='%23162630' stroke='%2358C4DD' stroke-width='3.2' cx='610' cy='715' r='55'/><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='610' y='115'><tspan font-style='italic'>a</tspan><tspan baseline-shift='sub' font-size='20'>1</tspan><tspan baseline-shift='super' font-size='20'>(1)</tspan></text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='610' y='315'><tspan font-style='italic'>a</tspan><tspan baseline-shift='sub' font-size='20'>2</tspan><tspan baseline-shift='super' font-size='20'>(1)</tspan></text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='610' y='515'><tspan font-style='italic'>a</tspan><tspan baseline-shift='sub' font-size='20'>3</tspan><tspan baseline-shift='super' font-size='20'>(1)</tspan></text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='34' text-anchor='middle' dominant-baseline='middle' x='610' y='715'><tspan font-style='italic'>a</tspan><tspan baseline-shift='sub' font-size='20'>4</tspan><tspan baseline-shift='super' font-size='20'>(1)</tspan></text></g><g><circle fill='%232E181A' stroke='%23FC6255' stroke-width='3.2' cx='1050' cy='340' r='58'/><circle fill='%232E181A' stroke='%23FC6255' stroke-width='3.2' cx='1050' cy='560' r='58'/><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='40' text-anchor='middle' dominant-baseline='middle' x='1050' y='340'>F</text><text fill='%23FFFFFF' font-family='Times New Roman, Georgia, serif' font-size='40' text-anchor='middle' dominant-baseline='middle' x='1050' y='560'>~F</text></g></svg>" alt="Neural Network Diagram" />
</p>

$$
\begin{aligned}
\color{#9A72AC}{\text{topology}} &= \{3, 4, 2\} \\
\color{#58C4DD}{\text{activations}} &= \{\color{#58C4DD}{a^{(0)}}, \color{#58C4DD}{a^{(1)}}, \color{#58C4DD}{a^{(2)}}\} \\
\color{#83C167}{\text{bias}} &= \{\color{#83C167}{b^{(1)}}, \color{#83C167}{b^{(2)}}\} \\
\color{#F4D03F}{\text{weights}} &= \{\color{#F4D03F}{W^{(1)}}, \color{#F4D03F}{W^{(2)}}\}
\end{aligned}
$$

Let **He initialization** standard deviation:

$$
\sigma = \sqrt{\frac{2.0}{\lvert \textcolor{#58C4DD}{n(a^{(l-1)})} \rvert}}
$$

Random distribution of $\sigma$ with $\mu$ at $0.0$:

$$
\text{dist}(0.0, \sigma)
$$

Where $l = \text{layer}$:

$$
\begin{aligned}
\color{#58C4DD}{a^{(l)}} &= \{0.0\} \times \color{#9A72AC}{\text{topology}_l}, && \text{for } l = 0, 1, 2 \\
\color{#F4D03F}{W^{(l)}} &= \{\text{dist}(0.0, \sigma)\} \times (\color{#9A72AC}{\text{topology}_{l-1}} \times \color{#9A72AC}{\text{topology}_l}), && \text{for } l = 1, 2 \\
\color{#83C167}{b^{(l)}} &= \{0.0\} \times \color{#9A72AC}{\text{topology}_l}, && \text{for } l = 1, 2
\end{aligned}
$$

---

### 1. Forward Pass

**$l = 0$ (Normalized Inputs):**

$$
\textcolor{#58C4DD}{a^{(0)}} = \lbrace \textcolor{#58C4DD}{dy'}, \textcolor{#58C4DD}{V'}, \textcolor{#58C4DD}{dx'} \rbrace
$$

$$
\textcolor{#58C4DD}{dy'} = \frac{dy}{h}, \qquad \textcolor{#58C4DD}{V'} = \frac{V}{V_{\max}}, \qquad \textcolor{#58C4DD}{dx'} = \frac{dx}{w} \qquad \text{(Normalized)}
$$

**$l = 1$:**

$$
\begin{aligned}
z^{(1)} &= \textcolor{#58C4DD}{a^{(0)}}\textcolor{#F4D03F}{W^{(1)}} + \textcolor{#83C167}{b^{(1)}} \\
\textcolor{#58C4DD}{a^{(1)}} &= \textcolor{#9A72AC}{\text{ReLU}}(z^{(1)})
\end{aligned}
$$

**$l = 2$:**

$$
\begin{aligned}
z^{(2)} &= \textcolor{#58C4DD}{a^{(1)}}\textcolor{#F4D03F}{W^{(2)}} + \textcolor{#83C167}{b^{(2)}} \\
\textcolor{#FC6255}{a^{(2)}} &= \textcolor{#9A72AC}{\text{softmax}}(z^{(2)})
\end{aligned}
$$

> **Note:** Forward Pass is computed at every frame.

---

### 2. Fitness Function

At the end of one generation's run, the metric of how well each bird (or neural network) did is evaluated with a fitness function $\color{#83C167}{f}$.

Inputs for fitness function is time alive ($t$) and score ($x$). If two birds have the same score, time is the tiebreaker.

$$
\color{#83C167}{f(x, t)} = \color{#83C167}{5x} + \color{#58C4DD}{t} - \color{#FC6255}{2t_{\text{ceiling}}}
$$

$\color{#FC6255}{-2t_{\text{ceiling}}}$ is to ensure that the model will get penalized if it kept staying at the ceiling and not pass any pipes.

---

### 3. Crossover (Recombination)

To make the next generation of birds better, take the **top 5 birds** with the highest fitness and randomly pick $\color{#F4D03F}{\text{weights}}$ and $\color{#83C167}{\text{biases}}$ among them to the new generation (**Multi-Parent Recombination**).

---

### 4. Mutation

To avoid the model from getting stuck in a local optimum, we have to introduce genetic diversity.

In this project, I'm going to use **Gaussian Mutation**. For each gene ($\color{#F4D03F}{\text{weights}}$ or $\color{#83C167}{\text{bias}}$), there is a small probability to add a random number from a normal distribution.

$$
\color{#FC6255}{x'_i} = \begin{cases} 
x_i + \color{#FC6255}{\mathcal{N}(0, \sigma^2)} & \text{if } r < p_m \\ 
x_i & \text{otherwise} 
\end{cases}
$$

---

## Evolution Cycle

```mermaid
graph TD
    Start([Gen Start]) --> FP[Forward Pass]
    FP -->|all birds die| MF[Measure Fitness]
    MF -->|get top 5| CO[Crossover]
    CO -->|got new gen| MU[Mutation]
    MU -->|+ diversity| End([Gen End])
    End -->|new gen start| Start

    style Start fill:#1C758A,stroke:#58C4DD,color:#fff
    style FP fill:#2B4C7E,stroke:#58C4DD,color:#fff
    style MF fill:#2D6A4F,stroke:#83C167,color:#fff
    style CO fill:#8A6D1C,stroke:#F4D03F,color:#fff
    style MU fill:#94424F,stroke:#FC6255,color:#fff
    style End fill:#5C3D6E,stroke:#9A72AC,color:#fff
```

---

## Fitness Function Evaluation

Since the fitness function is an educated guess, I'm going to graph it out to test whether my heuristic function supports empirical data.

* $\color{#83C167}{f(x, t)}$ — Combined 3D / contour evaluation of score and time alive
* $\color{#58C4DD}{f(t)}$ — Fitness over time alive
* $\color{#F4D03F}{f(x)}$ — Fitness over score