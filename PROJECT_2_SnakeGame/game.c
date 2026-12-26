#include<stdio.h>
#include<conio.h>//for getch()
#include<stdlib.h>//for system
#define cols 20
#define rows 20
char board [cols*rows];//builing empty box (400)
int isgameover=0;

void fill_board(){//this write in the memory of computer ,not on screen 
    int x,y;
    for(x=0;x<cols;x++){
        for(y=0; y<rows;y++){
            if(x==0 ||y==0||x==cols-1||y==rows-1){
                board[y*cols+x]='#';//filling the empty box with # , the # will placed with this condotion , it is not random 
            }
            else{
                 board[y*cols+x]=' ';

            }
        }
    }
}

void print_board(){//this shows the box on screen
    int x,y;
    for(y=0; y<rows;y++){
        for(x=0;x<cols;x++){
        
            putch(board[y*cols+x]);//putch is a datatype include conio.h , that prints one at a time 
                                  //without quote : go and get what is stored
        }
        putch('\n');
    }
}

#define max_lenght 400

struct snakepart {
    int x,y;  //x for head and y for body 


};
struct snake {
    int lenght;
    struct snakepart part[max_lenght];   
};
struct snake snake ;


int foodX=5;
int foodY=5;
void place_food(){
    foodX=rand()%18 + 1; //1 to 18 , inside the wall
    foodY=rand()%18 + 1;
}

int snakeX=10;
int snakeY=10;

void draw_snake(){
     board[foodY*cols+foodX]='o';
     for(int i=snake.lenght-1;i>0;i--){

     
     board[snake.part[i].y*cols +snake.part[i].x]='*';
     }
     board[snake.part[0].y*cols +snake.part[0].x]='@';
    }
    


void move_snake(int dx, int dy){//dx dy is the direction of origin x and y
    printf("x=%d y=%d",dx,dy);
for(int i=snake.lenght-1;i>0;i--){
    snake.part[i]=snake.part[i-1];
}
    snake.part[0].x+=dx;
    snake.part[0].y+=dy;

if(snake.part[0].x==foodX && snake.part[0].y==foodY){
    snake.lenght++;
    place_food();

}
else{
    if(snake.part[0].x==0 || snake.part[0].x==cols-1 || snake.part[0].y==0 || snake.part[0].y==rows-1){
     isgameover=1; //hit the wall

}

    else{
        for(int i=1; i<snake.lenght ; i++){
    if(snake.part[0].x==snake.part[i].x && snake.part[0].y==snake.part[i].y){
        isgameover=1;
    }
    }
}
}
}


void read_keyboard(){
    int ch = getch();// wait for you to press one key and gives it to the program, without needing to press enter 
    
    if(ch==0||ch==224){ //for this up down left right key(spacial key) , it shows 2 numbers first to the system
                        //at first it give the system 0 or 224 , which means a special key is coming after that the real number ashe , like 72 for up 
        ch=getch(); //if the first number is 0 or 224 that again getch() for which number to know the direction

        switch(ch){
            case 72: move_snake(0,-1);//up
            break;
            case 80: move_snake(0,1);//down
            break;
            case 75: move_snake(-1,0);//left
            break;
            case 77: move_snake(1,0);//right;
            break;
        }
    }
}
 

int main(int argc, int **argvc){ 

    printf("welcome to the game \n\n\n");
    printf("press any key to start\n");
    getch();

     snake.lenght=2;
        snake.part[0].x=10;
        snake.part[0].y=10;
        snake.part[1].x=10;
        snake.part[1].y=11;

         place_food();

        
    while(!isgameover){
        
        system("cls");
        
        fill_board();
        draw_snake();
        print_board();
    
        printf("points = %d\n",snake.lenght-2);
        ;
        read_keyboard();





    }
    printf("GAME OVER!! \n YOUR SCORE IS %d ",snake.lenght );
}
