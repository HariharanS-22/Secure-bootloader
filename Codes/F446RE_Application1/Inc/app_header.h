/*
 * app_header.h
 *
 *  Created on: 17-Dec-2026
 *      Author: Hariharan
 */

#ifndef APP_HEADER_H_
#define APP_HEADER_H_

typedef struct{
	uint32_t version;
	uint32_t size;
	uint32_t crc;
	uint32_t successFlag;
}app_header_t;

#endif /* APP_HEADER_H_ */
