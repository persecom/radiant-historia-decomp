#ifndef OS_OWNER_INFO_H
#define OS_OWNER_INFO_H
/* Firmware personal settings copied into the SDK's owner-info buffer. */
#define OS_FIRMWARE_USER_INFO_ADDRESS 0x02fffc80
enum OSOwnerInfoConstants {
    OS_OWNER_NICKNAME_BYTES = 0x14,
    OS_OWNER_COMMENT_BYTES = 0x34
};
#endif
