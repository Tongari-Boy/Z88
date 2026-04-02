#include <stdio.h>
#include <gb/gb.h>
#include <gb/hardware.h>
#include <gb/console.h>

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
 
    gotoxy(2,6);
    printf(" ");
    gotoxy(2,6);
    printf("Ping Pong");

    gotoxy(8,9);
    printf("easy");

    gotoxy(8,10);
    printf("normal");

    gotoxy(8,11);
    printf("hard");

    while(1){
        static UBYTE old_lv = 1;

        gotoxy(7,8+old_lv); /* 選択レベルの位置を設定*/
        printf(" ");

        gotoxy(7,8+lv);
        printf("*");

        old_lv = lv;

        key = joypad(); /* ボタン状態を取得*/

        if(key& J_SELECT){
            waitpadup();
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

    //cls()の代わり
    gotoxy(0,0);
    printf("\f");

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
    ball_x=10;
    ball_y=5;
    dir_x=1;
    dir_y=1;
    ball_num=3;
    score=0;

    for(i=0;;i++){

        gotoxy(0,0);
        printf("ball:%u score:%u",ball_num,score);
        
        wait(10 - lv*2);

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

        if((dir_y < 1) && (ball_y == 1)){
            dir_y = 1;
        }

        if((dir_x > 0) && (ball_x == 19)){
            dir_x = -1;
        }

        if((dir_y > 0) && (ball_y == 14)){
            if(ball_x >= x && ball_x <= x+2){
                dir_y = -1;
                score++;
            }
        }

        gotoxy(ball_x,ball_y);
        printf(" ");

        ball_x = ball_x + dir_x;
        ball_y = ball_y + dir_y;

        gotoxy(ball_x,ball_y);
        printf("o");

        /* ミス判定 */
        if(ball_y == 15){
            gotoxy(8,8);
            printf("miss");

            wait(60);

            gotoxy(ball_x, ball_y);
            printf(" ");

            gotoxy(8,8);
            printf("    ");

            ball_num--;
            wait(60);

            if(ball_num == 0){

                gotoxy(5,8);

                printf("Game Over!!");
                wait(120);

                //cls()の代わり
                gotoxy(0,0);
                printf("\f");
                
                return;
            }
            ball_x = 10;
            ball_y = 5;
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