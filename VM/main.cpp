#include "Graphics.h"
#include <cstdint>
#include <memory>
#include <iostream>

constexpr uint32_t RAM_SIZE = 0x40000000U;
constexpr uint32_t BIOS_SIZE = 0x2800U;
constexpr uint32_t BIOS_BASE = static_cast<uint32_t>(0x100000000ULL - 0x2800);



uint8_t* ram = nullptr;
uint8_t* bios = nullptr;

void allocateRam() {
	ram = (uint8_t*)calloc(RAM_SIZE, sizeof(uint8_t));
	bios = (uint8_t*)calloc(BIOS_SIZE, sizeof(uint8_t));
}
template<typename readType>
readType read(uint32_t addr) {

	if (addr + sizeof(readType) - 1 >= RAM_SIZE && addr < BIOS_BASE) {
		std::cerr << "atempting to write to memory outside accsessable range";
		exit(EXIT_FAILURE);
	}
	return 0;
}

int main() {
	
}