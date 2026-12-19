/*
 * bootloader.h
 *
 *  Created on: 16-Dec-2026
 *      Author: Hariharan
 */

#ifndef FLASH_LAYOUT_H_
#define FLASH_LAYOUT_H_


#define APP1_HEADER_ADDRESS    (0x08010000) // 256B
#define APP1_START_ADDRESS     (0x08010100) // 64KB + 128KB
#define APP1_MAX_SIZE		   (192 * 1024)

#define APP2_HEADER_ADDRESS    (0x08040000) // 256B
#define APP2_START_ADDRESS     (0x08040100) // 128KB + 128KB
#define APP2_MAX_SIZE		   (256 * 1024)


#endif /* FLASH_LAYOUT_H_ */
