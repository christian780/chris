#ifndef SETTINGS_H
#define SETTINGS_H

#include <windows.h>

extern DWORD handle_status;

#define MAX_BUFFER 80
#define MAX_HANDLE 40
#define ACTIVE 8

enum Settings{ NAN_HANDLE = 0,
                   MAX_64 = 64
};
extern int store_buffer[MAX_BUFFER];

void initialize_buffer();

void init_handle();

DWORD get_handle();

struct Pos_Settings{                //store pos and user setings, kits and profile

    int handle;
    long long userid;
};

void init_settings(Pos_Settings* ctx);
void init_buff(int *termux);

#endif // SETTINGS_H
