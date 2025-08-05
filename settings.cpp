#include <QDebug>

#include "settings.h"

int store_buffer[MAX_BUFFER];

static Pos_Settings *ctx;

DWORD handle_status;

void init_settings(Pos_Settings* ctx){

    ctx->handle = NAN_HANDLE;
    ctx->userid = MAX_64;
}

void initialize_buffer(){


    for(int buf_cnt = 0; buf_cnt < MAX_BUFFER; buf_cnt++ ){

        store_buffer[buf_cnt] = MAX_BUFFER;
    }

    if(ctx->handle != -1 && ctx->userid != 0)
    {}
}

void init_handle(){

    handle_status = MAX_HANDLE;

}

DWORD get_handle(){

    return handle_status;
}



DWORD set_base_handle(DWORD base_handle){

    if(base_handle != ACTIVE){
        exit(1);
    }
    else{

    }
}

void init_buff(int *termux){

    for(int index =0; index < MAX_BUFFER; index++){

        termux[index] = MAX_64;
    }
}
