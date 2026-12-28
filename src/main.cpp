#include <iostream>
#include <array>
#include <bitset>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <random>

#include "raylib.h"

//raylib stuff
/*
note nn means kk if youre looking at other places for info ig
*/
namespace
{
    constexpr int scale = 15;
    constexpr int screenWidth = 64 * scale;
    constexpr int screenHeight = 32 * scale;
    constexpr int fps = 60;
}

namespace
{
    constexpr int START_ADDRESS=0x200;
    constexpr int FONT_START_ADDRESS=0x50;

    //the sprite array each will decode to a sprite from 0 to F ig
    constexpr int FONTSET_SIZE=80;
    constexpr uint8_t fontset[FONTSET_SIZE] =
    {
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    constexpr std::array<int,16> keymap
    {
        KEY_X, KEY_ONE, KEY_TWO, KEY_THREE,   // 0 1 2 3
        KEY_Q, KEY_W, KEY_E, KEY_A,           // 4 5 6 7
        KEY_S, KEY_D, KEY_Z, KEY_C,           // 8 9 A B
        KEY_FOUR, KEY_R, KEY_F, KEY_V         // C D E F
    };
}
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
    Chip8()
        :m_gen(std::random_device{}()),m_dist(0,255)
    {
        m_pc=START_ADDRESS;//set the program counter to the start address 

        //now load the font in the rom 
        for(int i=0;i<FONTSET_SIZE;++i)
        {
            m_memory[FONT_START_ADDRESS+i]=fontset[i];
        }
    }
    void LoadRom(const std::filesystem::path& filename)
    {
        std::ifstream file(filename,std::ios::binary|std::ios::ate);//opens file at the very end so its easy to get size
        if(!file.is_open())
        {
            std::cerr<<"Could not open file"<<"\n";//not implementing error handling rn 
        }
        else
        {
            std::streampos size=file.tellg();
            char* buffer = new char[size]; 
            file.seekg(0, std::ios::beg);//fill the buffer 
            file.read(buffer, size);
            file.close();     

            for(int i=0;i<size;++i)
            {
                m_memory[START_ADDRESS+i]=buffer[i];
            }
            delete[] buffer;            
        }
    }

    std::uint8_t get_random_byte()
    {
        return m_dist(m_gen);
    }

    //the 32 opcode instructions : 

    //CLS : clear the display
    void OP_00E0()
    {
        m_video.fill(0);
    }
    //RET : return from a subroutine
    void OP_00EE()
    {
        m_sp--;
        m_pc=m_stack[m_sp];
    }
    //JP addr : interpreter must set the pc to nnn basically jump to it 
    void OP_1nnn()
    {
        std::uint16_t address=m_opcode&0x0FFFu;
        m_pc=address;
    }
    //2nnn : call the subroutine at address nnn
    //so we must :
    //1. increment the stack pointer 
    //puts the current pc on top of the stack 
    //the PC is set to nnn
    void OP_2nnn()
    {
        std::uint16_t address=m_opcode&0x0FFFu;
        m_stack[m_sp]=m_pc;
        m_sp++;        
        m_pc=address;
    }
    /*
    ok so the next one must the interpreter puts the value kk into register
    Vx where x is the location in the register where it must go 
    so first we need kk which means we need nn which is easy to get by the opcode 
    then we get the location x from the opcode itself then we put that shit into the register

    */
    void OP_6xnn()
    {
        std::uint8_t value=m_opcode&0x00FFu;
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_registers[x]=value;
    }
    /*
    now the one below will add the value nn to Vx not set it remember add it*/
    void OP_7xnn()
    {
        std::uint8_t value=m_opcode&0x00FFu;
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_registers[x]+=value;
    }
    /*
    Annn : set register I(m_index) to nnn 
    */
    void OP_Annn()
    {
        std::uint16_t value=m_opcode&0x0FFFu;
        m_index=value;
    }
    //skip the next instruction if Vx==kk
    void OP_3xnn()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];

        std::uint8_t nn=m_opcode&0x00FFu;
        if(nn==Vx)
        {
            m_pc+=2;
        }
    }
    //skip next instruction if Vx!=kk
    void OP_4xnn()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];

        std::uint8_t nn=m_opcode&0x00FFu;
        if(nn!=Vx)
        {
            m_pc+=2;
        }
    }
    //skip the next instruction if Vx=Vy
    void OP_5xy0()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        if(Vx==Vy)
        {
            m_pc+=2;
        }
    }
    //set Vx=Vy
    void OP_8xy0()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        m_registers[x]=m_registers[y];
    }
    //set Vx=Vx or Vy
    void OP_8xy1()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        m_registers[x]=m_registers[x]|m_registers[y];
    
    }
    //set Vx=Vx and Vy
    void OP_8xy2()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        m_registers[x]=m_registers[x]&m_registers[y];
    }
    //set Vx=Vx xor Vy
    void OP_8xy3()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        m_registers[x]=m_registers[x]^m_registers[y];
    }
    //set Vx= Vx + Vy and set Vf to carry ? 
    void OP_8xy4()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        m_registers[x]+=m_registers[y];
        if(Vx+Vy>255)
        {
            m_registers[0xFu]=1;
        }
        else
        {
            m_registers[0xFu]=0;
        }
    }
    //just look at the function man 
    void OP_8xy5()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        m_registers[x]-=m_registers[y];
        if(Vx>=Vy)
        {
            m_registers[0xFu]=1;
        }
        else
        {
            m_registers[0xFu]=0;
        }
        
    }
    void OP_8xy6()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        //first we do Vx = Vx SHR 1 
        std::bitset<8> test=m_registers[x];
        m_registers[x]=Vx>>1u;
        if(test[0]==1)
        {
            m_registers[0xFu]=1;
        }
        else
        {
            m_registers[0xFu]=0;
        }
        
    }
    void OP_8xy7()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        m_registers[x]=Vy-Vx;
        if(Vy>=Vx)
        {
            m_registers[0xFu]=1;
        }
        else
        {
            m_registers[0xFu]=0;
        }

        

    }
    void OP_8xyE()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];
        
        std::bitset<8> test=m_registers[x];
        m_registers[x]*=2;
        if(test[7]==1u)
        {
            m_registers[0xFu]=1;
        }
        else
        {
            m_registers[0xFu]=0;
        }
        
    }
    void OP_9xy0()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;

        std::uint8_t Vx=m_registers[x];
        std::uint8_t Vy=m_registers[y];

        if(Vx!=Vy)
        {
            m_pc+=2;
        }

    }
    void OP_Bnnn()
    {
         std::uint16_t nnn=m_opcode&0x0FFFu;
         std::uint8_t V0=m_registers[0x0u];
         m_pc=nnn+V0;
    }
    void OP_Cxnn()
    {
        std::uint8_t rand=get_random_byte();
        std::uint8_t nn=m_opcode&0x00FFu;
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;

        m_registers[x]=(nn&rand);
    }
    //Keyboard functions below
    void OP_Ex9E()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];

        if(m_keypad[Vx&0xFu])
        {
            m_pc+=2;
        }
    }
    void OP_ExA1()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];

        if(!m_keypad[Vx&0xFu])
        {
            m_pc+=2;
        }
    }
    
    void OP_Fx0A()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;

        for(std::uint8_t key{0};key<16;++key)
        {
            if(m_keypad[key])
            {
                m_registers[x]=key;
                return;          
            }
        }
        m_pc-=2;
    }
    //Timer functions below  
    void OP_Fx07()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_registers[x]=m_delayTimer;
    }
    void OP_Fx15()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_delayTimer=m_registers[x];
    }
    void OP_Fx18()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_soundTimer=m_registers[x];
    }
    void OP_Fx1E()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        m_index+=m_registers[x];
    }
    void OP_Fx29()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];
        m_index=FONT_START_ADDRESS+(Vx*5);
    }
    void OP_Fx33()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];

        m_memory[m_index+2]=Vx%10;
        Vx/=10;
        m_memory[m_index+1]=Vx%10;
        Vx/=10;
        m_memory[m_index]=Vx%10;
    }
    void OP_Fx55()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];
        for(std::size_t i{0};i<=x;i++)
        {
            m_memory[m_index+i]=m_registers[i];
        }
    }
    void OP_Fx65()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t Vx=m_registers[x];
        for(std::size_t i{0};i<=x;i++)
        {
            m_registers[i]=m_memory[m_index+i];
        }

    }

    void OP_Dxyn()
    {
        std::uint8_t x=(m_opcode&0x0F00u)>>8u;
        std::uint8_t y=(m_opcode&0x00F0u)>>4u;
        std::uint8_t n=m_opcode&0x000Fu;

        std::uint8_t Vx=m_registers[x]%64;
        std::uint8_t Vy=m_registers[y]%32;

        m_registers[0xF] = 0;

        for(std::size_t i{0}; i<n; ++i)
        {
            std::uint8_t sprite_byte=m_memory[m_index+i];
            std::bitset<8> raw(sprite_byte);
            for (int col{0}; col < 8; ++col)
            {
                int px = Vx + col;
                int py = Vy + i;
                if (px >= 64 || py >= 32) continue;

                uint32_t& pixel = m_video[py * 64 + px];

                if (raw[7 - col])
                {
                    if(pixel==0xFFFFFFFFu)
                    {
                        pixel=0x00000000u;
                        m_registers[0xFu]=1;
                    }
                    else if(pixel==0x00000000u)
                    {
                        pixel=0xFFFFFFFF;
                    }
                }

            }
        }
    }
    void cycle()
    {
        //so we need to get the instruction right how tho ? 
        //read the instruction from memory and then the other instruction as well and store them for later execution
        m_opcode=(m_memory[m_pc]<<8u)|(m_memory[m_pc+1]);
        m_pc+=2;
        switch(m_opcode&0xF000u)
        {
            case 0x0000:
                if(m_opcode==0x00E0u)
                {
                    OP_00E0();
                }
                else if(m_opcode==0x00EEu)
                {
                    OP_00EE();
                }
                break;
            case 0x1000:
                OP_1nnn();
                break;
            case 0x2000:
                OP_2nnn();
                break;                
            case 0x6000:
                OP_6xnn();
                break;                
            case 0x7000:
                OP_7xnn();
                break;
            case 0xA000: 
                OP_Annn(); 
                break;
            case 0xD000:
                OP_Dxyn();
                break;
            case 0x3000: OP_3xnn(); break;
            case 0x4000: OP_4xnn(); break;
            case 0x5000: OP_5xy0(); break;
            case 0x8000:
                switch(m_opcode&0x000Fu)
                {
                    case 0x0: OP_8xy0(); break;
                    case 0x1: OP_8xy1(); break;
                    case 0x2: OP_8xy2(); break;
                    case 0x3: OP_8xy3(); break;
                    case 0x4: OP_8xy4(); break;
                    case 0x5: OP_8xy5(); break;
                    case 0x6: OP_8xy6(); break;
                    case 0x7: OP_8xy7(); break;
                    case 0xE: OP_8xyE(); break;
                }
                break;
            case 0x9000: OP_9xy0(); break;
            case 0xB000: OP_Bnnn(); break;
            case 0xC000: OP_Cxnn(); break;
            case 0xE000:
                switch(m_opcode&0x00FFu)
                {
                    case 0x9E: OP_Ex9E(); break;
                    case 0xA1: OP_ExA1(); break;
                }
                break;
            case 0xF000:
                switch(m_opcode&0x00FFu)
                {
                    case 0x07: OP_Fx07(); break;
                    case 0x0A: OP_Fx0A(); break;
                    case 0x15: OP_Fx15(); break;
                    case 0x18: OP_Fx18(); break;
                    case 0x1E: OP_Fx1E(); break;
                    case 0x29: OP_Fx29(); break;
                    case 0x33: OP_Fx33(); break;
                    case 0x55: OP_Fx55(); break;
                    case 0x65: OP_Fx65(); break;
                }
                break;
        }
    }

    const std::array<uint32_t, 64 * 32>& video() const { return m_video; }

    void tickTimers()
    {
        if(m_delayTimer>0) --m_delayTimer;
        if(m_soundTimer>0) --m_soundTimer;
    }
    void setKey(int key, bool pressed)
    {
        m_keypad[key]=pressed;
    }
};


int main()
{
    InitWindow(screenWidth,screenHeight,"raylib example - basic window");
    SetTargetFPS(fps);
    Chip8 chip8;
    chip8.LoadRom("roms/tetris.ch8");
    while(!WindowShouldClose())//detect if the window close key has been pressed -> esc or the top right thingy ig
    {

        for(int key{0};key<16;++key)
        {
            chip8.setKey(key,IsKeyDown(keymap[key]));
        }
        for(std::size_t i{0};i<12;i++)
        {
            chip8.cycle();
        }
        chip8.tickTimers(); 
        BeginDrawing();
        ClearBackground(BLACK);
        for (int row = 0; row < 32; ++row)
            for (int col = 0; col < 64; ++col)
                if (chip8.video()[row * 64 + col] != 0)
                    DrawRectangle(col * scale, row * scale, scale, scale, RAYWHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}