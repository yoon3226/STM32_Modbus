#ifndef __MODBUS_H__
#define __MODBUS_H__

#include <stdint.h>

#if 0
typedef struct {
	uint16_t UI_CMD_VERSION; // 100?
} ui_w_muti_regs_t; /* Write Multiple Registers */
#endif

typedef struct {
	uint16_t cb_fw_ver;	// 0x0064(100)
	union{
			uint16_t	cb_status;
			struct {
				uint32_t cb_run_status : 1; // bit field 0
				uint32_t cb_photo_status : 1; // bit field 1, 숫자 1은 16개중 비트 한개를 할당 한다는 뜻
				uint32_t cb_reserved15 : 14; // bit field 2~15
			} cb_status_bf; /*bit fields */
	}cb_status_data; // 101
	uint16_t cb_fw_ver2; // 0x0066(102)
} ui_r_regs_t; /* Read Input Registers */

extern ui_r_regs_t ui_r_data;
extern uint16_t __modbusBlankCheck;

void init_ui_r_data(void);
void proc_ui_mb_proto(void);
void proc_ui_mb_proto_ctrl_data(void);

void push_ringbuffer(uint8_t comdt);

void modbusFrameSearch();
uint16_t comLen();

void modbusMainProcessing();
void mbcmd_read_word_rtu(uint8_t cmd);
void mbcmd_write_word_multiple_rtu();

void comFlush();

uint8_t mb_get_byte_rtu();
uint16_t mb_get_word_rtu();
uint8_t read_ringbuffer();

void mb_inc_pointer();

void mb_put_byte_rtu(uint8_t dt);
void mb_ui_r_data_put();
void mb_crc_compute(uint8_t rch);

void comPut(uint8_t);

#endif
