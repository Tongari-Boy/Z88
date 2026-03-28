#include <stdio.h>
#include <gb/gb.h>
#include <gb/hardware.h>

/* wait関数 */
void wait(UINT8 t){
    UINT8 i;
    for(i=0;i<t;i++){
        wait_vbl_done();
    }
}

/* スタート関数 */
UBYTE start(){
    UBYTE lv;
    UBYTE key;

    lv = 1;

    printf(" ");    
    gotoxy(2,6);    /* gotoxyを有効にする*/
    printf("P i n g  P o n g \n\n\n");  /* スタート画面*/
    printf("        easy\n");
    printf("        normal\n");
    printf("        hard\n");

    while(1){
        gotoxy(7,8+lv); /* 選択レベルの位置を設定*/
        printf("*");   /* 選択レベルを表示*/

        key = joypad(); /* ボタン状態を取得*/

        if(key& J_SELECT){
            waitpadup();
            printf(" ");
            if( lv == 3){
                lv=1;
            }
            else{
                lv++;
            }
        }
        if(key& J_START){
            waitpadup();
            break;
        }
    }
    return lv;
}

/* プレイ関数 */
void play(UBYTE lv){
    UBYTE key;
    UBYTE x;        /* ラケットx方向*/
    UBYTE ball_x;   /* ボールX座標*/
    UBYTE ball_y;   /* ボールy座標*/
    UBYTE i;    /* カウンタ */
    UBYTE ball_num; /* 残りボール数*/
    INT8 dir_x;     /* ボールx方向*/
    INT8 dir_y;     /* ボールy方向*/
    UWORD score;

    x=9;
    ball_x=0;
    ball_y=0;
    dir_x=1;
    dir_y=1;
    ball_num=3;
    score=0;

    for(i=0;;i++){

        gotoxy(0,0);
        printf("ball:%u score:%u",ball_num,score);

        wait(60 - lv*15);

        /* ラケットの移動 */
        key = joypad();
        gotoxy(x,15);
        printf("   ");

        if(key& J_RIGHT){
            if(x < 17){
                x++;
            }
        }
        if(key& J_LEFT){
            if(x > 0){
                x--;
            }
        }
        gotoxy(x,15);
        printf("---");

        if(i%2 == 1){
            continue;
        }

        /* ボールの移動 */
        if((dir_x < 0) && (ball_x == 0)){
            dir_x = 1;
        }

        if((dir_y < 0) && (ball_y == 0)){
            dir_y = 1;
        }

        if((dir_x > 0) && (ball_x == 19)){
            dir_x = -1;
        }

        if((dir_y > 0) && (ball_y == 15)){
            dir_y = -1;
            score++;
        }
    

        gotoxy(ball_x,ball_y);
        printf(" ");

        ball_x = ball_x + dir_x;
        ball_y = ball_y + dir_y;

        gotoxy(ball_x,ball_y);
        printf("o");

        /* ミス判定 */
        if(ball_y == 16){
            gotoxy(8,8);
            printf("miss");

            ball_num--;
            wait(255);
            wait(255);
            wait(255);
            wait(255);


            if(ball_num == 0){

                gotoxy(5,8);

                printf("Game Over!!");
                wait(255);
                wait(255);
                wait(255);
                wait(255);
                wait(255);
                wait(255);
                wait(255);
                wait(255);
                
                return;
            }
            ball_x = 0;
            ball_y = 0;
            dir_y = 1;
        }
    }
}

/* メイン関数 */
void main(){
    DISPLAY_ON;

    UBYTE lv;

    while (1)
    {
        lv=start();
        play(lv);
    }
}