# How the Pole Falls 🥋

This page explains the physics behind Deadline Dojo in plain words.

## The picture

Imagine a pencil standing on its tip, or a broom balanced on your hand.
If it leans even a tiny bit, gravity pulls it over, and the more it
leans, the faster it falls. To keep it up, you have to move your hand
under it, fast and at the right time.

Our simulated pole works the same way.

## The two numbers that describe the pole

| Name    | Meaning                                      | Unit            |
|---------|----------------------------------------------|-----------------|
| `theta` | How much the pole leans. 0 means straight up | radians         |
| `omega` | How fast the pole is tipping over             | radians/second  |

## What happens every millisecond

Every 1 millisecond (`dt = 0.001` seconds) the simulator does three things:

1. **Work out the pull.** Gravity pulls the pole over harder the more it leans:

   `acceleration = (gravity / pole_length) * sin(theta) + push`

2. **Update the speed.** The tipping speed grows by the acceleration:

   `omega = omega + acceleration * dt`

3. **Move the pole.** The lean changes by the speed:

   `theta = theta + omega * dt`

Doing this 1000 times per second makes the pole fall (or stand) smoothly.

## The numbers we use

- `gravity = 9.81` (how hard the Earth pulls)
- `pole_length = 0.5` (half a meter)
- `dt = 0.001` (one millisecond per step)

## What is `push`?

`push` is the cart moving under the pole to catch it.

- With **no push** (0.0), the pole always falls.
- With the **right push**, pushed at the right time, the pole stays up.

The controller (the "brain") decides how hard to push. That is in
`pid.c` and is explained in its own page.

## When has the pole "fallen"?

When it leans more than **1.0 radian** (about 57 degrees) in either
direction. After that it is past the point of no return, so the
simulation stops. The function `pole_fallen()` checks this.

## Why timing matters

If the brain is late by even a few milliseconds, the push arrives too
late, the pole tips further, and it falls. That is exactly why this
project exists: to show that on a normal computer the brain can be
late, and on QNX (a real-time operating system) it is always on time.

## Honest limits of this model

- It is a **simplified** model. The cart is not simulated, so `push`
  acts directly on the pole's tipping.
- There is **no friction** and no wind.
- It uses a simple step-by-step update, which is accurate enough with
  a 1 millisecond step.

It is good enough to show the idea: **late = fall, on time = stand.**