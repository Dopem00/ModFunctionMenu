#pragma once

class InputBlocker
{
public:
    enum class BlockState : std::uint32_t
    {
        kNotBlocked = 0,
        kBlocked = 1,
        kWantUnblock = 2,
    };

    [[nodiscard]] static bool IsNotBlocked() noexcept { return _state.load() == BlockState::kNotBlocked; }

    static void SetBlocked() noexcept { _state.store(BlockState::kBlocked); }

    static void TryWantUnblock() noexcept
    {
        auto expected = BlockState::kBlocked;
        _state.compare_exchange_strong(expected, BlockState::kWantUnblock);
    }

    [[nodiscard]] static bool HandleWantUnblock() noexcept
    {
        if (auto currentState = _state.load(); currentState == BlockState::kWantUnblock) {
            return _state.compare_exchange_strong(currentState, BlockState::kNotBlocked);
        }
        return false;
    }

private:
    static inline std::atomic<BlockState> _state{ BlockState ::kNotBlocked };
};

class InputManager
{
public:
    static void Process(const RE::InputEvent* const* a_event);
    static void Cleanup();

    // Hotkey switches for the host API (API.cpp), as in the build bundled with Risa's All In One Menu 7.2.2:
    // the open hotkey and the close hotkey (iHotkey + iModifier) can be turned off by a host menu; the iExtraExit
    // keys (Esc) still close the menu. Both start on.
    static inline std::atomic<bool> openHotkeyEnabled{ true };
    static inline std::atomic<bool> closeHotkeyEnabled{ true };

private:
    static inline std::uint32_t _configVersion{ 0 };
};
