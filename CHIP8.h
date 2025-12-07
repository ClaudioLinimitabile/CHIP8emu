#pragma once

#include <cstdint>
#include <string>

class CHIP8{
    public:
    CHIP8(); //constructor

    //METHOD FOR APPLICATION USAGE//
    void CYCLE();
    bool loadROM(const std::string &filepath);
    uint8_t* getVideo();
    void debug();
    void setKey(uint8_t key, uint8_t setter); // key, 1/0
    uint8_t getST();

    private:
    //component
    uint8_t RAM[1024*4];
    uint8_t Vx[16]; //16 register V0 to VF
    uint16_t I; // addres register
    uint8_t DT; // ST and DT should be decresed at 0 at a rate of 60hz
    uint8_t ST; // they are delay timer and sound timer
    uint16_t PC; // program counter
    uint8_t SP; // stack pointer
    uint16_t STACK[16];

    //video screen 0 off 1 on
    uint8_t VIDEO[64*32];

    //input keys (16 total)
    uint8_t KEYPAD[16];

    //other data
    const uint16_t PROGRAM_START = 0x200u;
    const uint16_t FONT_START = 0x50u;
    uint16_t oppcode;

    //font 0-F
    uint8_t FONTS[5*16]={0xF0,0x90,0x90,0x90,0xF0,
                        0x20,0x60,0x20,0x20,0x70,
                        0xF0,0x10,0xF0,0x80,0xF0,
                        0xF0,0x10,0xF0,0x10,0xF0,
                        0x90,0x90,0xF0,0x10,0x10,
                        0xF0,0x80,0xF0,0x10,0xF0,
                        0xF0,0x80,0xF0,0x90,0xF0,
                        0xF0,0x10,0x20,0x40,0x40,
                        0xF0,0x90,0xF0,0x90,0xF0,
                        0xF0,0x90,0xF0,0x10,0xF0,
                        0xF0,0x90,0xF0,0x90,0x90,
                        0xE0,0x90,0xE0,0x90,0xE0,
                        0xF0,0x80,0x80,0x80,0xF0,
                        0xE0,0x90,0x90,0x90,0xE0,
                        0xF0,0x80,0xF0,0x80,0xF0,
                        0xF0,0x80,0xF0,0x80,0x80};
    //--------------------------------------------//
    
    //oppcode//  after fetching we recognize the oppcode and pass one of this
    void SYS();     //0nnn // old instruction now ignored ()
    void CLS();     //00E0 //clear display
    void RET();     //00EE // return from a subrutine
    void JP();      //1nnn // jump to location nnn
    void CALL();    //2nnn // call soubroutine at nnn
    void SEVX();    //3xkk // skip next instruction if Vx = kk
    void SNEVX();   //4xkk // Skip next instruction if Vx != kk
    void SEVXVY();  //5xy0 // Skip next instruction if Vx = Vy
    void LDVX();    //6xkk // Set Vx = kk
    void ADDVX();   //7xkk // Set Vx = Vx + kk
    void LDVXVY();  //8xy0 // Set Vx = Vy
    void ORVXVY();  //8xy1 // Set Vx = Vx OR Vy
    void ANDVXVY(); //8xy2 // Set Vx = Vx AND Vy
    void XORVXVY(); //8xy3 // Set Vx = Vx XOR Vy
    void ADDVXVY(); //8xy4 // Set Vx = Vx + Vy, set VF = carry
    void SUBVXVY(); //8xy5 // Set Vx = Vx - Vy, set VF = NOT borrow
    void SHRVXVY(); //8xy6 // Set Vx = Vx SHR 1
    void SUBNVXVY();//8xy7 // Set Vx = Vy - Vx, set VF = NOT borrow
    void SHLVXVY(); //8xyE // Set Vx = Vx SHL 1
    void SNEVXVY(); //9xy0 // Skip next instruction if Vx != Vy
    void LDI();     //Annn // Set I = nnn
    void JPV0();    //Bnnn // Jump to location nnn + V0
    void RNDVX();   //Cxkk // Set Vx = random byte AND kk
    void DRWVXVY(); //Dxyn // Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = collision
    void SKPVX();   //Ex9E // Skip next instruction if key with the value of Vx is pressed
    void SKNPVX();  //ExA1 // Skip next instruction if key with the value of Vx is not pressed
    void LDVXDT();  //Fx07 // Set Vx = delay timer value.
    void LDVXK();   //Fx0A // Wait for a key press, store the value of the key in Vx
    void LDDTVX();  //Fx15 // Set delay timer = Vx
    void LDSTVX();  //Fx18 // Set sound timer = Vx
    void ADDIVX();  //Fx1E // Set I = I + Vx
    void LDFVX();   //Fx29 // Set I = location of sprite for digit Vx
    void LDBVX();   //Fx33 // Store BCD representation of Vx in memory locations I, I+1, and I+2
    void LDIVX();   //Fx55 // Store registers V0 through Vx in memory starting at location I
    void LDVXI();   //Fx65 // Read registers V0 through Vx from memory starting at location I

    //other internal functions//
    void decodeNexecute();
};
