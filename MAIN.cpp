#include <iostream>
#include <chrono>
#include <string>
#include <conio.h>
#include "CHIP8.h"

#include <windows.h>

void beep_chip8() {
    Beep(800, 16);   // frequenza 800 Hz, durata 16 ms (1 tick a ~60Hz)
}

int main(){
    CHIP8 chip8;

    std::string path = "ROMS/Space Invaders [David Winter].ch8";

    bool res = chip8.loadROM(path);

    auto lastCycleTime = std::chrono::high_resolution_clock::now();

    while(res){
        auto currentTime = std::chrono::high_resolution_clock::now();
		float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastCycleTime).count();

        if (dt > 16.66)
		{
            if(_kbhit()){
                int k = _getch();

                if(k=='1') chip8.setKey(1,1);
                else if(k=='2') chip8.setKey(2,1);
                else if(k=='3') chip8.setKey(3,1);
                else if(k=='4') chip8.setKey(0xC,1);
                else if(k=='q') chip8.setKey(4,1);
                else if(k=='w') chip8.setKey(5,1);
                else if(k=='e') chip8.setKey(6,1);
                else if(k=='r') chip8.setKey(0xD,1);
                else if(k=='a') chip8.setKey(7,1);
                else if(k=='s') chip8.setKey(8,1);
                else if(k=='d') chip8.setKey(9,1);
                else if(k=='f') chip8.setKey(0xE,1);
                else if(k=='z') chip8.setKey(0xA,1);
                else if(k=='x') chip8.setKey(0,1);
                else if(k=='c') chip8.setKey(0xB,1);
                else if(k=='v') chip8.setKey(0xF,1);
            }
            else{
                chip8.setKey(0,0);
                chip8.setKey(1,0);
                chip8.setKey(2,0);
                chip8.setKey(3,0);
                chip8.setKey(4,0);
                chip8.setKey(5,0);
                chip8.setKey(6,0);
                chip8.setKey(7,0);
                chip8.setKey(8,0);
                chip8.setKey(9,0);
                chip8.setKey(0xA,0);
                chip8.setKey(0xB,0);
                chip8.setKey(0xC,0);
                chip8.setKey(0xD,0);
                chip8.setKey(0xE,0);
                chip8.setKey(0xF,0);
            }

            if(chip8.getST()>0){
                beep_chip8();
            }

            system("cls");

			lastCycleTime = currentTime;

			chip8.CYCLE();

            chip8.debug();
		}
    }
    return 0;
}