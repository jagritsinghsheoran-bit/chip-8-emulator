#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <random>

class Chip8
{
private:
	std::array<uint8_t,16>m_registers{};//used to store memory addresses 
	std::array<uint8_t,4096>m_memory{};
	uint16_t m_index{};
	uint16_t m_pc{};
	std::array<uint16_t,16>m_stack{};
	uint8_t m_sp{};
	uint8_t m_delayTimer{};
	uint8_t m_soundTimer{};
	std::array<uint8_t,16>m_keypad{};
	std::array<uint32_t,64*32>m_video{};
	uint16_t m_opcode;

    std::mt19937 m_gen;
    std::uniform_int_distribution<std::uint8_t>m_dist;
    

public:
    Chip8();
    void LoadRom(const std::filesystem::path& filename);
    std::uint8_t get_random_byte();
    void OP_00E0();
    void OP_00EE();
    void OP_1nnn();
    void OP_2nnn();
    void OP_6xnn();
    void OP_7xnn();
    void OP_Annn();
    void OP_3xnn();
    void OP_4xnn();
    void OP_5xy0();
    void OP_8xy0();
    void OP_8xy1();
    void OP_8xy2();
    void OP_8xy3();
    void OP_8xy4();
    void OP_8xy5();
    void OP_8xy6();
    void OP_8xy7();
    void OP_8xyE();
    void OP_9xy0();
    void OP_Bnnn();
    void OP_Cxnn();
    void OP_Ex9E();
    void OP_ExA1();
    void OP_Fx0A();
    void OP_Fx07();
    void OP_Fx15();
    void OP_Fx18();
    void OP_Fx1E();
    void OP_Fx29();
    void OP_Fx33();
    void OP_Fx55();
    void OP_Fx65();
    void OP_Dxyn();
    void cycle();
    const std::array<uint32_t, 64 * 32>& video() const;
    void tickTimers();
    void setKey(int key, bool pressed);
};
