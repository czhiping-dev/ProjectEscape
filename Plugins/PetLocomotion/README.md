# Pet Locomotion

## Install

Copy `PetLocomotion.uplugin` and the `Source` folder into `Plugins/PetLocomotion` in the destination project. Build its Editor target and reopen Unreal. The plugin targets Unreal Engine 5.8 and uses only Unreal Engine modules.

## Blueprint

1. Use a Character with an AI Controller. Set **Auto Possess AI** to **Placed in World or Spawned** if the Character should acquire its controller automatically.
2. Place the Character and destination on a connected navmesh. Press **P** in the level viewport to see the navigable area.
3. Replace an existing **AI Move To** call with **Walk To Location**. Connect **Self** to **Character** and the world-space vector to **Destination**. Call it once per new goal on the server.

For a simple comparison, compute `Get Actor Location + Get Actor Forward Vector × Distance`. Try **60 cm** and **600 cm** with the same node and a clear, flat path. The 60 cm move should spend most of its time accelerating and braking. The 600 cm move should have a sustained stretch at walking speed.

## C++

Add `PetLocomotion` to your calling module's dependencies in its `.Build.cs`. Include the library and pass the controlled Character and its destination.

```cpp
#include "PetLocomotionLibrary.h"

// Inside your Character or controller code:
const auto Result = UPetLocomotionLibrary::WalkToLocation(PetCharacter, Destination);
```

## Tuning

| Setting | Default | Effect |
| --- | ---: | --- |
| Max Walk Speed | 200 cm/s | Caps the pet's walking speed |
| Max Acceleration | 200 cm/s² | Controls how quickly the pet speeds up |
| Braking Deceleration | 250 cm/s² | Controls how quickly the pet slows down |
| Acceptance Radius | 10 cm | Distance from the projected goal at which the move can finish |

The Blueprint node hides the movement tuning pins under **Advanced**. Each call applies the settings to Character Movement for this and subsequent moves. It enables acceleration-driven path following and sets separate braking friction to zero so the braking deceleration controls the stop.

The function projects the destination onto the navmesh and requires a complete path. **Request Successful** means path following started. **Already At Goal** means the destination was within the reach test. **Failed** can indicate invalid settings, a missing AI Controller, or an unreachable destination. For the outcome of a move that started, bind the AI Controller's **MoveCompleted** event before calling the function.

## Animation

In the Animation Blueprint, use the Character's horizontal velocity length as the target speed. On each animation update, set the idle/walk blend's speed input using **FInterp To**. Feed in the previous smoothed speed, the target speed, the animation delta time, and an interpolation rate of **6** as a starting point. This smooths the pose transition and leaves travel speed under Character Movement.
