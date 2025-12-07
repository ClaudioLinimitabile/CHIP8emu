#include "CHIP8.h"
#include <iostream>
#include <cstring>
#include <cstdint>
#include <random>
#include <fstream>
#include <string>

//construct
CHIP8::CHIP8(){
    memset(RAM, 0, sizeof(RAM));
    memset(Vx, 0, sizeof(Vx));
    memset(STACK, 0, sizeof(STACK));
    memset(KEYPAD, 0, sizeof(KEYPAD));
    memset(VIDEO, 0, sizeof(VIDEO));

    oppcode = 0;

    I = 0;
    DT = 0;
    ST = 0;

    SP = 0;
    PC=PROGRAM_START; // set PC 0x200

    for(int i=0;i<5*16;i++){
        RAM[FONT_START+i]=FONTS[i];  // LOAD FONT IN RAM
    }
}

// these are the execute opcode //
void CHIP8::SYS(){
    // ignored put a log for debug
    std::cout << "SYS " << std::hex << (oppcode & 0x0FFF) << " ignored\n";
}

void CHIP8::CLS(){
    memset(VIDEO,0,sizeof(VIDEO));
}

void CHIP8::RET(){
    PC = STACK[SP];
    SP--;
}

void CHIP8::JP(){
    uint16_t addres = oppcode & 0x0FFFu;

    PC = addres;
}

void CHIP8::CALL(){
    SP++;
    STACK[SP] = PC;
    uint16_t addres = oppcode & 0x0FFFu;
    PC = addres;
}

void CHIP8::SEVX(){
    uint16_t reg = (oppcode & 0x0F00u) >> 8u;
    uint16_t value = (oppcode & 0x00FFu);
    if(Vx[reg]==value){
        PC+=2u;
    }
}

void CHIP8::SNEVX(){
    uint16_t reg = (oppcode & 0x0F00u) >> 8u;
    uint16_t value = (oppcode & 0x00FFu);
    if(Vx[reg]!=value){
        PC+=2u;
    }
}

void CHIP8::SEVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    if(Vx[regx]==Vx[regy]){
        PC+=2u;
    }
}

void CHIP8::LDVX(){
    uint16_t reg = (oppcode & 0x0F00u) >> 8u;
    uint16_t value = (oppcode & 0x00FFu);
    Vx[reg] = value;
}

void CHIP8::ADDVX(){
    uint16_t reg = (oppcode & 0x0F00u) >> 8u;
    uint16_t value = (oppcode & 0x00FFu);
    Vx[reg] = Vx[reg] + value;
}

void CHIP8::LDVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    Vx[regx]=Vx[regy];
}

void CHIP8::ORVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    Vx[regx] = Vx[regx] | Vx[regy];
}

void CHIP8::ANDVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    Vx[regx] = Vx[regx] & Vx[regy];
}

void CHIP8::XORVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    Vx[regx] = Vx[regx] ^ Vx[regy];
}

void CHIP8::ADDVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    uint16_t res = Vx[regx] + Vx[regy];
    if(res>0xFFu){
        Vx[0xFu] = 1u;
    }
    else{
        Vx[0xFu] = 0u;
    }
    res = res & 0x00FFu;
    Vx[regx] = res;
}

void CHIP8::SUBVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    if(Vx[regx]>Vx[regy]){
        Vx[0xFu] = 1u;
    }
    else{
        Vx[0xFu] = 0u;
    }
    Vx[regx] = (Vx[regx] - Vx[regy]) & 0xFFu;
}

void CHIP8::SHRVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    Vx[0xF] = Vx[regx] & 0x01u;
    Vx[regx] = Vx[regx] >> 1u;
}

void CHIP8::SUBNVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    if(Vx[regx]<Vx[regy]){
        Vx[0xFu] = 1u;
    }
    else{
        Vx[0xFu] = 0u;
    }
    Vx[regx] = (Vx[regy] - Vx[regx]) & 0xFFu;
}

void CHIP8::SHLVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    Vx[0xF] = (Vx[regx] >> 7u) & 0x01u;
    Vx[regx] = Vx[regx] << 1u;
}

void CHIP8::SNEVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    if(Vx[regx]!=Vx[regy]){
        PC+=2u;
    }
}

void CHIP8::LDI(){
    uint16_t value = oppcode & 0x0FFFu;
    I = value;
}

void CHIP8::JPV0(){
    uint16_t addres = oppcode & 0x0FFFu;

    PC = Vx[0] + addres;
}

void CHIP8::RNDVX(){
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<uint8_t> dist(0, 255);

    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t val = (oppcode & 0x00FFu);

    uint8_t r = dist(rng);

    Vx[regx] = r & val;
}

void CHIP8::DRWVXVY(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint16_t regy = (oppcode & 0x00F0u) >> 4u;
    uint16_t val = (oppcode & 0x000Fu);

    uint8_t xpos = Vx[regx] % 64;  // wrap screen
    uint8_t ypos = Vx[regy] % 32;

    Vx[0xF] = 0u;

    for(int i = 0; i<val; i++){
        uint8_t byte = RAM[I+i];
        for(int j = 0; j<8; j++){
            uint8_t pixell = byte & (0x80u >> j);
            uint8_t* screenPixel = &VIDEO[(ypos + i) * 64 + (xpos + j)];

            if(pixell){
                if (*screenPixel == 0xFFu)
				{
					Vx[0xF] = 1;
				}
                *screenPixel ^= 0xFFu;
            }
        }
    }
}

void CHIP8::SKPVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    if(KEYPAD[Vx[regx]]==1){
        PC+=2;
    }
}

void CHIP8::SKNPVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    if(KEYPAD[Vx[regx]]==0){
        PC+=2;
    }
}

void CHIP8::LDVXDT(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    Vx[regx] = DT;
}

void CHIP8::LDVXK(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    for(uint8_t i = 0; i<16; i++){
        if(KEYPAD[i]==1){
            Vx[regx] = i;
            return;
        }
    }

    PC -= 2;
}

void CHIP8::LDDTVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    DT = Vx[regx];
}

void CHIP8::LDSTVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    ST = Vx[regx];
}

void CHIP8::ADDIVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    I = I + Vx[regx];
}

void CHIP8::LDFVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    I = FONT_START + (Vx[regx]*5);
}

void CHIP8::LDBVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;
    uint8_t val = Vx[regx];

    RAM[I] = val/100;
    RAM[I+1] = (val/10) % 10;
    RAM[I+2] = val % 10;
}

void CHIP8::LDIVX(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    for(uint8_t i=0; i<=regx; i++){
        RAM[I+i] = Vx[i];
    }
}

void CHIP8::LDVXI(){
    uint16_t regx = (oppcode & 0x0F00u) >> 8u;

    for(uint8_t i=0; i<=regx; i++){
        Vx[i] = RAM[I+i];
    }
}

//DECODER// decode should start the execute so tecnicaly the function is decodeandexecute //

void CHIP8::decodeNexecute(){
    uint16_t comp = oppcode & 0xF000u;
    if(comp == 0u){
        if((oppcode & 0x0FFFu) == 0x00E0u){
            CLS();
        }
        else if((oppcode & 0x0FFFu) == 0x00EEu){
            RET();
        }
        else{
            SYS();
        }
    }
    else if(comp == 0x1000u){
        JP();
    }
    else if(comp == 0x2000u){
        CALL();
    }
    else if(comp == 0x3000u){
        SEVX();
    }
    else if(comp == 0x4000u){
        SNEVX();
    }
    else if(comp == 0x5000u){
        SEVXVY();
    }
    else if(comp == 0x6000u){
        LDVX();
    }
    else if(comp == 0x7000u){
        ADDVX();
    }
    else if(comp == 0x8000u){
        if((oppcode & 0x000Fu) == 0u){
            LDVXVY();
        }
        else if((oppcode & 0x000Fu) == 1u){
            ORVXVY();
        }
        else if((oppcode & 0x000Fu) == 2u){
            ANDVXVY();
        }
        else if((oppcode & 0x000Fu) == 3u){
            XORVXVY();
        }
        else if((oppcode & 0x000Fu) == 4u){
            ADDVXVY();
        }
        else if((oppcode & 0x000Fu) == 5u){
            SUBVXVY();
        }
        else if((oppcode & 0x000Fu) == 6u){
            SHRVXVY();
        }
        else if((oppcode & 0x000Fu) == 7u){
            SUBNVXVY();
        }
        else if((oppcode & 0x000Fu) == 0xEu){
            SHLVXVY();
        }
    }
    else if(comp == 0x9000u){
        SNEVXVY();
    }
    else if(comp == 0xA000u){
        LDI();
    }
    else if(comp == 0xB000u){
        JPV0();
    }
    else if(comp == 0xC000u){
        RNDVX();
    }
    else if(comp == 0xD000u){
        DRWVXVY();
    }
    else if(comp == 0xE000u){
        if((oppcode & 0x00FFu) == 0x009Eu){
            SKPVX();
        }
        else if((oppcode & 0x00FFu) == 0x00A1u){
            SKNPVX();
        }
    }
    else if(comp == 0xF000u){
        if((oppcode & 0x00FFu) == 0x0007u){
            LDVXDT();
        }
        else if((oppcode & 0x00FFu) == 0x000Au){
            LDVXK();
        }
        else if((oppcode & 0x00FFu) == 0x0015u){
            LDDTVX();
        }
        else if((oppcode & 0x00FFu) == 0x0018u){
            LDSTVX();
        }
        else if((oppcode & 0x00FFu) == 0x001Eu){
            ADDIVX();
        }
        else if((oppcode & 0x00FFu) == 0x0029u){
            LDFVX();
        }
        else if((oppcode & 0x00FFu) == 0x0033u){
            LDBVX();
        }
        else if((oppcode & 0x00FFu) == 0x0055u){
            LDIVX();
        }
        else if((oppcode & 0x00FFu) == 0x0065u){
            LDVXI();
        }
    }
    else{
        printf("Unknown opcode: 0x%04X\n", oppcode);
    }
}

void CHIP8::CYCLE(){
    oppcode = (RAM[PC] << 8u) | RAM[PC+1];

    PC += 2;

    decodeNexecute();

    if(DT>0) DT--;
    if(ST>0) ST--;
}

bool CHIP8::loadROM(const std::string &filepath){
    std::ifstream rom(filepath, std::ios::binary | std::ios::ate);
    if (!rom.is_open()) {
        std::cerr << "Error: could not open the ROM\n";
        return false;
    }

    std::streamsize size = rom.tellg();
    rom.seekg(0, std::ios::beg);

    if (size > (4096 - 0x200)) {
        std::cerr << "Error: ROM too big\n";
        return false;
    }

    std::vector<char> buffer(size);
    if (!rom.read(buffer.data(), size)) {
        std::cerr << "Reading Error\n";
        return false;
    }

    for (int i = 0; i < size; i++) {
        RAM[0x200 + i] = static_cast<uint8_t>(buffer[i]);
    }

    return true;
}

uint8_t* CHIP8::getVideo(){
    return VIDEO;
}

void CHIP8::debug() {
    std::cout << "Registers:\n";
    for (int i = 0; i < 16; i++) {
        std::cout << "V" << std::hex << i << ": " << std::hex << +Vx[i] << "  ";
        if (i % 4 == 3) std::cout << "\n";
    }

    std::cout << "I: " << std::hex << I
              << "  PC: " << PC
              << "  SP: " << +SP
              << "  DT: " << +DT
              << "  ST: " << +ST << "\n";

    std::cout << "Stack: ";
    for (int i = 0; i <= SP; i++) {
        std::cout << std::hex << STACK[i] << " ";
    }
    std::cout << "\n";

    std::cout << "Screen:\n";
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 64; x++) {
            std::cout << (VIDEO[y * 64 + x] ? "#" : ".");
        }
        std::cout << "\n";
    }
}

void CHIP8::setKey(uint8_t key, uint8_t setter){
    KEYPAD[key] = setter;
}

uint8_t CHIP8::getST(){
    return ST;
}