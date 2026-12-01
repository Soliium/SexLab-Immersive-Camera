#pragma once

namespace slic
{
    enum class ParticipantKind
    {
        Male,
        Female,
        Futa,  // SexLab P+ sex override only
        Creature
    };

    struct Participant
    {
        RE::ActorHandle handle;
        ParticipantKind kind{ ParticipantKind::Male };

        bool operator==(const Participant&) const = default;
    };

    // The SexLab scene the player is in, if any. One implementation per framework, picked at kDataLoaded.
    // Everything except event handling runs on the main thread.
    class ISceneProvider
    {
    public:
        virtual ~ISceneProvider() = default;

        // "SexLab", "SexLab P+" or "none".
        [[nodiscard]] virtual std::string_view Name() const = 0;

        // Re-reads the player's scene. Returns true when the thread or its cast changed.
        virtual bool Poll() = 0;

        // Forgets everything, for a game load.
        virtual void Reset() = 0;

        // True once after a SexLab event arrived, as a hint to poll now.
        [[nodiscard]] virtual bool ConsumeDirty() = 0;

        [[nodiscard]] virtual bool InScene() const = 0;
        // Between the scene's first stage and the start of its ending.
        [[nodiscard]] virtual bool IsPlaying() const = 0;
        [[nodiscard]] virtual bool IsFinishing() const = 0;
        // The player was unlocked from a scene that's still playing, as Move Scene does.
        [[nodiscard]] virtual bool IsPaused() const = 0;

        [[nodiscard]] virtual int ThreadIndex() const = 0;
        [[nodiscard]] virtual const std::vector<Participant>& Participants() const = 0;
    };

    namespace Scene
    {
        // Picks the provider for what's installed and logs the choice. Call once on kDataLoaded.
        void Initialize();

        // The active provider. A no-op provider before Initialize or when SexLab isn't installed.
        [[nodiscard]] ISceneProvider& Get();
    }
}
