#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum { LMIPTV360_SIM_DISPLAY, LMIPTV360_SIM_OUTPUT, LMIPTV360_SIM_FONTS, LMIPTV360_SIM_MAPPED };
void lmiptv360_board_sim_init(void);
int lmiptv360_board_sim_active(void);
int lmiptv360_board_sim_family(void);
// -1: não sobrepor; 0/1: caminho pedido explicitamente pela bancada.
int lmiptv360_board_sim_driver(void);
int lmiptv360_board_sim_display_ok(int native);
const char* lmiptv360_board_sim_name(void);
// 0: desktop normal; 1: contrato simulado. SD mantém o viewport tanto em safe quanto native.
int lmiptv360_board_sim_extent(int requested, int native, int* width, int* height);
int lmiptv360_board_sim_sd(void);
float lmiptv360_board_sim_aspect(void);
int lmiptv360_board_sim_mapped(int native);
uint32_t lmiptv360_board_sim_budget(void);
unsigned lmiptv360_board_sim_frame_delay(void);
int lmiptv360_board_sim_step(unsigned stage);
void lmiptv360_board_sim_log(void);
#ifdef __cplusplus
}
#endif
