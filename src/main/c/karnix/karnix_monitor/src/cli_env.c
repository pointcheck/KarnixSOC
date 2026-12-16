#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "soc.h"
#include "utils.h"
#include "env.h"
#include "qspi.h"

volatile extern uint32_t console_rx_buf_len;

void show_help(char *argv[], int argn);

// Erase NOR flash sectors dedicated for ENV
int cli_cmd_env_erase(void) {

	uint32_t addr = ENV_MEM_ADDRESS;

	for(int i = 0; i < ENV_MEM_SIZE; i += 4096) {

		xprintf("0x%X ", (addr + i));
		fflush(stdout);

		qspi_erase_sector((uint32_t)(addr+i));

		if(!qspi_wait_progress(100000)) {
			xprintf("nor erase: timeout!\r\n");
			return -1;
		}

		if(console_rx_buf_len)
			break;
	}

	xprintf("\r\n");

	return 0;
}


// Load ENV structure from NOR flash to RAM pointed by 'environment'
int cli_cmd_env_load(void) {

	if(environment == NULL)
		environment = (struct EnvHeader*) malloc(ENV_MEM_SIZE);
	else
		environment = (struct EnvHeader*) realloc(environment, ENV_MEM_SIZE);

	if(environment == NULL) {
		xprintf("%s: failed to alloc %d bytes for ENV!\r\n", "env", ENV_MEM_SIZE);
		return -1;
	}

	memcpy((void*)environment, (void*)ENV_MEM_ADDRESS, ENV_MEM_SIZE);
	
	return 0;
}


void cli_cmd_env(char *argv[], int argn) {

	if(argv[1] && strnstr(argv[1], "print", 5)) { // print environment variable

		if(environment == NULL) {
			xprintf("%s: env not allocated!\r\n");
			return;
		}

		unsigned char *p = (unsigned char *)environment;
		int env_count = 0;

		while(1) {

			if(p >= (unsigned char *)environment + ENV_MEM_SIZE)
				break;

			int var_name_len = p[0];
			int var_value_len = p[1];

			if(var_name_len) {
				char *var_name = p + 2;
				char *var_value = var_name + var_name_len;

				if(var_name_len == 255 || var_name_len == 255) // erased flash block ?
					break;

				#if(DEBUG_CLI)
				if(var_name >= (char *)environment + ENV_MEM_SIZE) {
					xprintf("%s: %s = 0x%08x points outsize of ENV_MEM region (%d@0x%08x)\r\n",
						"env", "var_name", var_name, ENV_MEM_SIZE, ENV_MEM_ADDRESS);
					break;
				}
				#endif

				#if(DEBUG_CLI)
				if(var_value >= (char *)environment + ENV_MEM_SIZE) {
					xprintf("%s: %s = 0x%08x points outsize of ENV_MEM region (%d@0x%08x)\r\n",
						"env", "var_value", var_value, ENV_MEM_SIZE, ENV_MEM_ADDRESS);
					break;
				}
				#endif

				xprintf("%s: %s = %s\r\n", "env", var_name, var_value);

				p = (unsigned char*)var_value + var_value_len; 
			}
		}

		xprintf("%s: %d env variables found\r\n", "env", env_count);

		return;
	} 


	if(argv[1] && strnstr(argv[1], "erase", 5)) { // erase NOR sectors containing env vars
		uint32_t addr = ENV_MEM_ADDRESS;

		xprintf("%s: erasing sectors: ", "env");
		
	        uint32_t t0 = get_mtime();

		cli_cmd_env_erase();
	
        	uint32_t t1= get_mtime();

	        xprintf("%s: erase completed in %u uS, qspi status = 0x%X\r\n", "env", t1-t0, qspi_get_status());

		return;
	}


	if(argv[1] && strnstr(argv[1], "load", 4)) { // load NOR sectors containing env vars
		
	        uint32_t t0 = get_mtime();

		int ret = cli_cmd_env_load();
	
        	uint32_t t1= get_mtime();

		if(ret == 0)
	        	xprintf("%s: loaded from 0x%X@0x%X in %u uS\r\n", "env", ENV_MEM_SIZE, ENV_MEM_ADDRESS, t1-t0);

		return;
	}


	if(argv[1] && strnstr(argv[1], "save", 4)) { // save env vars to NOR flash

		if(environment == NULL) {
			xprintf("%s: env not allocated!\r\n");
			return;
		}

		xprintf("%s: erasing sectors: ", "env");
		
	        uint32_t t0 = get_mtime();

		int ret = cli_cmd_env_erase();
	

		if(ret < 0) {
	        	xprintf("%s: failed saving env to NOR region 0x%X@0x%X, status = 0x%X\r\n", "env",
				ENV_MEM_SIZE, ENV_MEM_ADDRESS, qspi_get_status());
			return;
		}

	       	xprintf("%s: copying from 0x%X@0x%X to 0x%X\r\n", "env", ENV_MEM_SIZE, environment, ENV_MEM_ADDRESS);

		memcpy((void*)ENV_MEM_ADDRESS, (void*)environment, ENV_MEM_SIZE);

        	uint32_t t1 = get_mtime();

	        xprintf("%s: saved to 0x%X@0x%X in %u uS, qspi status = 0x%X\r\n", "env", ENV_MEM_SIZE, ENV_MEM_ADDRESS,
			t1-t0, qspi_get_status());

		return;
	}

	show_help(argv, argn);
}

