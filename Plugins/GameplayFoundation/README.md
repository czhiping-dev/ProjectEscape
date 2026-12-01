# Gameplay Foundation

Gameplay Foundation is a source plugin for Unreal Engine 5.8. It provides a replicated Gameplay Ability System component, an optional character base, startup ability and effect grants, and Enhanced Input bindings keyed by gameplay tags.

## Install

1. Copy this folder into the host project's `Plugins` directory and enable **Gameplay Foundation**. The plugin declares its dependencies on Gameplay Abilities and Enhanced Input.
2. For C++ consumers, add `GameplayFoundation` to the host module's dependencies in its `.Build.cs`. Also declare engine module dependencies your code uses directly, such as `GameplayAbilities`, `GameplayTags`, and `EnhancedInput`.
3. Choose a subclass of `AFoundationCharacter` as the default pawn in your GameMode, or use `UFoundationAbilitySystemComponent` on your own actor. With your own actor, implement `IAbilitySystemInterface` and initialize owner and avatar actor info when they're ready on the server and relevant clients.

## Grant and bind an ability

1. Define a gameplay tag in the host project, for example `Input.Ability.Interact`. Create a gameplay ability and a `FoundationAbilitySet` data asset. Add the ability and tag to the asset's **Abilities** list. An empty input tag grants the ability for other activation paths.
2. Assign the asset to the character's **Startup Ability Set**. The character grants it on the server once per pawn instance when first possessed. A new pawn gets its own set. Use **Effects** for startup modifiers and for tags that should share an effect's lifetime.
3. Create an Input Action and Mapping Context in the host project. For the component-based C++ path, set the project's **Default Input Component Class** to `FoundationInputComponent` or a subclass. Call `BindAbilityInputs` in `SetupPlayerInputComponent`, supplying the action, the same tag used in the ability set, and the character's ASC:

   ```cpp
   void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
   {
       Super::SetupPlayerInputComponent(PlayerInputComponent);

       if (UFoundationInputComponent* Input = Cast<UFoundationInputComponent>(PlayerInputComponent))
       {
           Input->BindAbilityInputs(AbilityInputBindings, GetFoundationAbilitySystem());
       }
   }
   ```

   Declare `AbilityInputBindings` as an editable `TArray<FFoundationAbilityInputBinding>` and add and remove the host's mapping context through the Enhanced Input local player subsystem. A Blueprint can instead connect its Enhanced Input action's Started, Completed, and Canceled events to the ASC's input functions directly.
4. For a held ability, derive it from `UFoundationGameplayAbility` and enable **Cancel on Input Release**. Set the ability's GAS net execution policy for the behavior you want. Use **Activate Once on Granted** for an ability that should attempt activation on grant and be removed when it ends.

## Replicated tags

Call `AddReplicatedLooseTagIfAbsent` and `RemoveReplicatedLooseTagIfPresent` on the server for state owned by your gameplay code. Add checks for a matching tag. Remove releases the count added by this helper for the exact tag, preserving tags granted by other gameplay systems. The ASC replicates the current tag state to clients.
