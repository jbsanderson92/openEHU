/*
 * open_ehu.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openEHU)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_EHU_H
#define OPEN_EHU_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SDAR_IBUS_DIAG_RX_ID       0x253u
#define SDAR_IBUS_DIAG_TX_ID       0x653u
#define SDAR_IBUS_UUDT_TX_ID       0x553u

#define EHU_IBUS_DIAG_RX_ID        0x258u
#define EHU_IBUS_DIAG_TX_ID        0x658u
#define EHU_IBUS_UUDT_TX_ID        0x558u

#define UHP_IBUS_DIAG_RX_ID        0x259u
#define UHP_IBUS_DIAG_TX_ID        0x659u
#define UHP_IBUS_UUDT_TX_ID        0x559u

#define ONSTAR_ALT_DIAG_RX_ID      0x24Du
#define ONSTAR_ALT_DIAG_TX_ID      0x64Du
#define ONSTAR_IBUS_DIAG_RX_ID     0x25Du
#define ONSTAR_IBUS_DIAG_TX_ID     0x65Du
#define ONSTAR_IBUS_UUDT_TX_ID     0x55Du

static inline void ehu_build_ae_cmd(uint8_t can_sf[8], uint8_t cpid, uint8_t param) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x03u;
    can_sf[1] = 0xAEu;
    can_sf[2] = cpid;
    can_sf[3] = param;
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_EHU_H */
