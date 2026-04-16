#include "types.h" // Different headers for xv6
#include "stat.h"
#include "user.h"

#define PAGE_SIZE 4096
#define OFFSET_MASK 0x0FFF 
#define SHIFT_AMOUNT 12    

// Mock Page Table
int page_table[16] = {5, 2, 8, -1, 12, 1, 9, 3, -1, 7, 4, 6, 10, 15, 11, 14};

uint translate_address(ushort virtual_address) { //have to use uint because uint32_t isn't supported
	// 1. Extract the virtual page number (VPN)
	// Shifting right by 12 moves the top 4 bits down to the bottom
	uint vpn = virtual_address >> SHIFT_AMOUNT;

	// 2. Extract the offset
	// Using AND with 0x0FFF keeps only the bottom 12 bits
	uint offset = virtual_address & OFFSET_MASK;

	// 3. Look up the physical frame
	int frame = page_table[vpn];

	// 4. Check for Page Fault
	if (frame == -1) {
		printf(1, "Page Fault! ");
		return 0;
	}

	// 5. Combine Frame and Offset
	// We move the frame number UP to the top bits and "OR" the offset in
	uint physical_address = (frame << SHIFT_AMOUNT) | offset;

	return physical_address;
}

int main(int argc, char *argv[]) {
	ushort va1 = 0x1A2B; // Page 1, Offset 0xA2B (uint16_t doesn't work in this version of xv6)
	ushort va2 = 0x3004; // Page 3, Offset 0x004

	printf(1, "VA: 0x%x -> PA: 0x%x\n", va1, translate_address(va1));
	printf(1, "VA: 0x%x -> PA: 0x%x\n", va2, translate_address(va2));

	exit();
}