// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================
#include <FreeImage.h>  // image rendering
#include <map>         // image rendering
#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;
 int demospeed=0;                     // controlling speed in the time function for demo car


bool colorsle=false;                           ///  for slecting color of the car
bool intro=true;                           //// variable for the first  page shown
bool game=false;
bool gameend =false;

string color;    //////car color

int arr[20][20]={};
int box = 40;

int score = 0;

int counttime=0;                              //for the time in game
 int timeleft=180;
  
/// @brief control the movement bool
bool movingLeft = true,movingup=false;
bool movingLeft1 = true,movingup1=false;     
bool movingLeft2 = true,movingup2=false;
bool movingLeft3 = true,movingup3=false;



bool drop = false;
bool drop1 = false;
bool drop2 = false;
bool pick =false;
bool pick1 =false;
bool pick2 =false;


int rx=4, ry =4;   //  for the person
int rx1=1, ry1 =7;
int rx2=18, ry2 =2;


int dropx=1,dropy=19;  ////drop position



int colY=19 , rowX=0;    ///   for main car location

 /// demo car four location

 int col2y=14,row2x=13;
 int col3y=14,row3x=13;
 int col4y=14,row4x=13;
 int col5y=14,row5x=13;
 

 



int movecount=0;  //for changing movement of car
int movecount1=0;  //for changing movement of car
int movecount2=0;  //for changing movement of car
int movecount3=0;  //for changing movement of car



bool police=false;     ////  assing ti key d to enable it
int movecountpolice=0;  // for police car
int colpy=14,rowpx=15;  ///////police car
bool movingLeftp = true,movingupp=false;

///==================for sting size and image rendering this function is made by claud


GLuint GetTexture(const char* filename)
{
    static map<string, GLuint> cache;
    if (cache.count(filename)) return cache[filename];

    FREE_IMAGE_FORMAT fif = FreeImage_GetFileType(filename, 0);
    if (fif == FIF_UNKNOWN) fif = FreeImage_GetFIFFromFilename(filename);
    if (fif == FIF_UNKNOWN) return 0;

    FIBITMAP* dib = FreeImage_Load(fif, filename);
    FIBITMAP* dib32 = FreeImage_ConvertTo32Bits(dib);
    int w = FreeImage_GetWidth(dib32);
    int h = FreeImage_GetHeight(dib32);
    BYTE* data = FreeImage_GetBits(dib32);

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_BGRA, GL_UNSIGNED_BYTE, data);

    FreeImage_Unload(dib32);
    FreeImage_Unload(dib);
    cache[filename] = tex;
    return tex;
}
void DrawImageFile(const char* filename, float x, float y, float width, float height)
{
    GLuint tex = GetTexture(filename);
    if (tex == 0) return;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + width, y);
    glTexCoord2f(1, 1); glVertex2f(x + width, y + height);
    glTexCoord2f(0, 1); glVertex2f(x, y + height);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}
inline void DrawBigString(float x, float y, string str, float* color, float size, float set) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(size, size, 1.0);
    glColor3fv(color);
    glLineWidth(set);
    for (int i = 0; i < str.length(); i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, str[i]);
    }
    glPopMatrix();
}



///==================for sting size and image rendering this function is made by claud






void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

 void randomno(int row2x ,int col2y){

     do{
      row2x= rand()% 19;
       col2y= rand()% 19;
                          }while(arr[row2x][col2y]==1 || arr[row2x][col2y]==2||
    arr[row2x][col2y]==3 ||     arr[row2x][col2y]==4   ||   arr[row2x][col2y]==5||
arr[row2x][col2y]==6||arr[row2x][col2y]==7 ||arr[row2x][col2y]==8 ||arr[row2x][col2y]==9);

  }

//          
void arryclear(){
    for( int i =0 ;i<20 ; i++){
        for( int j= 0 ; j < 20; j++){
            arr[i][j]=0;
        }
    }
}

void restartgame()
{
    // Reset score and time
    score = 0;
    timeleft = 180;
    counttime = 0;

    // Reset main car
    rowX = 0;
    colY = 19;

    // Reset demo cars
    int col2y=14,row2x=13;
 int col3y=12,row3x=2;
 int col4y=12,row4x=4;
 int col5y=12,row5x=3;


    movingLeft = true;
    movingup = false;

    movingLeft1 = true;
    movingup1 = false;
bool movingLeft2 = true,
movingup2=false;
bool movingLeft3 = true,
movingup3=false;

  int movecount=0;  //for changing movement of car
int movecount1=0;  //for changing movement of car
int movecount2=0;  //for changing movement of car
int movecount3=0;


    // Reset people
    rx = 4; ry = 4;
    rx1 = 1; ry1 = 7;
    rx2 = 18; ry2 = 2;

    // Reset pickup/drop positions
    dropx = 1;
    dropy = 19;

    pick = false;
    pick1 = false;
    pick2 = false;

    drop = false;
    drop1 = false;
    drop2 = false;

    // Clear array
    arryclear();

    // Start gameplay directly
    intro = false;
    colorsle = true;
    game = true;
    gameend = false;

    glutPostRedisplay();
}

void drawCar() {
    // DrawSquare(rowX * box, colY * box, 40, colors[GREEN]);
  
   int carX = rowX * box;
   int carY = colY * box;
 arr[rowX][colY]=5;

 
// DrawImageFile("c1.jpeg",carX,carY,40,40);
if(color=="red" ){
 DrawSquare(carX, carY,40,  colors[RED]);}
 if(color=="yellow" ){ DrawSquare(carX, carY,40,  colors[YELLOW]);}

    DrawSquare(carX+12,carY+20,20,colors[BLACK]);//roof

    DrawCircle(carX+9,carY,5,colors[BLACK]);//tyre

    DrawCircle(carX +35,carY,5,colors[BLACK]);//tyre

    DrawString(carX+8,carY+10,"T",colors[BLACK]);//string

   
}


void collisioncar(){

///=========================================================================================police car

    if(arr[rowX][colY] ==arr[rowpx][colpy] && score>15 && police){      score-=10;
   
    rowX=0;colY=19;}




//======================================================================car collision cheak


    if(arr[rowX][colY] ==arr[row2x][col2y] ){      score-=5;
   
    
     do{
      row2x= rand()% 19;
       col2y= rand()% 19;
                          }while(arr[row2x][col2y]==1 || arr[row2x][col2y]==2||
    arr[row2x][col2y]==3 ||     arr[row2x][col2y]==4   ||   arr[row2x][col2y]==5||
arr[row2x][col2y]==6||arr[row2x][col2y]==7 ||arr[row2x][col2y]==8 ||arr[row2x][col2y]==9);

  }
// randomno(row2x,col2y);}
   //===============================================cccc2
 
 
   if(arr[rowX][colY] ==arr[row3x][col3y] && score>=0){      score-=5;
   
    
     do{
      row3x= rand()% 19;
       col3y= rand()% 19;
                          }while(arr[row3x][col3y]==1 || arr[row3x][col3y]==2||
    arr[row3x][col3y]==3 ||     arr[row3x][col3y]==4   ||   arr[row3x][col3y]==5||
arr[row3x][col3y]==6 || arr[row3x][col3y]==7 || arr[row3x][col3y]==8|| arr[row3x][col3y]==9);

  }

// randomno(row3x,col3y);}
  ////==========================================================car 3

   if(arr[rowX][colY] ==arr[row4x][col4y] && score>=40){      score-=5;
   
    
     do{
      row4x= rand()% 19;
       col4y= rand()% 19;
                          }while(arr[row4x][col4y]==1 || arr[row4x][col3y]==2||
    arr[row4x][col4y]==3 ||     arr[row4x][col4y]==4   ||   arr[row4x][col4y]==5||
arr[row4x][col4y]==6 || arr[row4x][col4y]==7 || arr[row4x][col4y]==8|| arr[row4x][col4y]==9);

  }
   
//=====================================================================================car4
 if(arr[rowX][colY] ==arr[row5x][col5y] && score>=55){      score-=5;
   
    
     do{
      row5x= rand()% 19;
       col5y= rand()% 19;
                          }while(arr[row5x][col5y]==1 || arr[row5x][col5y]==2||
    arr[row5x][col5y]==3 ||     arr[row5x][col5y]==4   ||   arr[row5x][col5y]==5||
arr[row5x][col5y]==6 || arr[row5x][col5y]==7 || arr[row5x][col5y]==8|| arr[row5x][col5y]==9);

  }
  //=========================================================================================
  //====================================================================================
//======================================================================person collision cheak

    if( ( arr[rowX][colY] == arr[rx][ry] )&& pick==false){       score-=5;
    
     
    do{
      rx= rand()% 19;
       ry= rand()% 19;}while(arr[rx][ry]==1 || arr[rx][ry]==2  || arr[rx][ry]==3 
    || arr[rx][ry]==4|| arr[rx][ry]==5  || arr[rx][ry]==6 ||arr[rx][ry]==6
||arr[rx][ry]==7||arr[rx][ry]==8||arr[rx][ry]==9);

  
  }
//====================================================p2
if(  arr[rowX][colY] == arr[rx1][ry1] && pick1==false){       score-=5;
    
     
    do{
      rx1= rand()% 19;
       ry1= rand()% 19;}while(arr[rx1][ry1]==1 || arr[rx1][ry1]==2  || arr[rx1][ry1]==3 
    || arr[rx1][ry1]==4|| arr[rx1][ry1]==5  || arr[rx1][ry1]==6 ||arr[rx1][ry1]==6
||arr[rx1][ry1]==7||arr[rx1][ry1]==8||arr[rx1][ry1]==9);

  
  }

//======================================================================p3
if(  arr[rowX][colY] == arr[rx2][ry2] && pick2==false){       score-=5;
    
     
    do{
      rx2= rand()% 19;
       ry2= rand()% 19;}while(arr[rx2][ry2]==1 || arr[rx2][ry2]==2  || arr[rx2][ry2]==3 
    || arr[rx2][ry2]==4|| arr[rx2][ry2]==5  || arr[rx2][ry2]==6  || arr[rx2][ry2]==7
 || arr[rx2][ry2]==8 || arr[rx2][ry2]==9);

  
  }
}

void democar(){
  if (true){
    
    int car2x = (row2x * box);
int car2y = (col2y * box);
 arr[row2x][col2y]=6;

 DrawSquare(car2x, car2y,40,  colors[BLUE]);

    DrawSquare(car2x+12,car2y+20,20,colors[BLACK]);//roof

    DrawCircle(car2x+9,car2y,5,colors[BLACK]);//tyre

    DrawCircle(car2x +35,car2y,5,colors[BLACK]);//tyre

    DrawString(car2x+8,car2y+10," car",colors[BLACK]);//string

  }

    //=======================cc2
   if (score>=0){
    int car3x = (row3x * box);
int car3y = (col3y * box);
 arr[row3x][col3y]=7;

 DrawSquare(car3x, car3y,40,  colors[BLUE]);

    DrawSquare(car3x+12,car3y+20,20,colors[BLACK]);//roof

    DrawCircle(car3x+9,car3y,5,colors[BLACK]);//tyre

    DrawCircle(car3x +35,car3y,5,colors[BLACK]);//tyre

    DrawString(car3x+8,car3y+10," car",colors[BLACK]);//string
   }

//=====================================================cc3
 if (score>=40){

 int car4x = (row4x * box);
int car4y = (col4y * box);
 arr[row4x][col4y]=8;

 DrawSquare(car4x, car4y,40,  colors[BLUE]);

    DrawSquare(car4x+12,car4y+20,20,colors[BLACK]);//roof

    DrawCircle(car4x+9,car4y,5,colors[BLACK]);//tyre

    DrawCircle(car4x +35,car4y,5,colors[BLACK]);//tyre

    DrawString(car4x+8,car4y+10," car",colors[BLACK]);//string}
//=============================================================================cc4
 if (score>=55){
int car5x = (row5x * box);
int car5y = (col5y * box);
 arr[row5x][col5y]=9;

 DrawSquare(car5x, car5y,40,  colors[BLUE]);

    DrawSquare(car5x+12,car5y+20,20,colors[BLACK]);//roof

    DrawCircle(car5x+9,car5y,5,colors[BLACK]);//tyre

    DrawCircle(car5x +35,car5y,5,colors[BLACK]);//tyre

    DrawString(car5x+8,car5y+10," car",colors[BLACK]);//string}

}
}
}


void policecar(){
    if (score>=10 && police){
        

    int carpx = (rowpx * box);
int carpy = (colpy * box);
 arr[rowpx][colpy]=10;

 DrawSquare(carpx, carpy,40,  colors[GREEN]);

    DrawSquare(carpx+12,carpy+20,20,colors[BLACK]);//roof

    DrawCircle(carpx+9,carpy,5,colors[BLACK]);//tyre

    DrawCircle(carpx +35,carpy,5,colors[BLACK]);//tyre

    DrawString(carpx+8,carpy+10," car",colors[BLACK]);//string

    }}

 void movepolicecar(){
 if (score>=10 && police){
    
int x=rowpx,y=colpy;


    
    if (movingLeftp && movecountpolice<=2  ) {
        

  
   rowpx -= 1;  
        

        if ( x-2<0|| arr[x-2][y]==1  ||  arr[x-2][y]==2 || arr[x-2][y]==3  || arr[x-2][y]==4
         || arr[x-2][y]==6 ||arr[x-2][y]==7 ||arr[x-2][y]==8
        ||arr[x-2][y]==9) {
          
          
            movingLeftp = false; 
            movecountpolice++;
        }


    } else if(movingLeftp==false && movecountpolice<=2) {
        rowpx += 1;            
        if (    x+2>19 ||arr[x+2][y]==1  ||  arr[x+2][y]==2   ||arr[x+2][y]==3  ||arr[x+2][y]==4
        ||arr[x+2][y]==6 ||arr[x+2][y]==7||arr[x+2][y]==8
    ||arr[x+2][y]==9) {
     
            movingLeftp = true; 
             movecountpolice++;
        }
    }



    if (movingupp && movecountpolice>2  ) {
        

  
   colpy -= 1;  
        

        if (y-2<0  || arr[x][y-2]==1  ||  arr[x][y-2]==2  ||  arr[x][y-2]==3 ||  arr[x][y-2]==4
          ||  arr[x][y-2]==6   ||  arr[x][y-2]==7  ||  arr[x][y-2]==8
         ||  arr[x][y-2]==9) {
       
            movingupp = false; 
            movecountpolice++;
        }


    } else if(movingupp==false && movecountpolice>2) {
        colpy += 1;

        if (  y+2>19 ||arr[x][y+2]==1  ||  arr[x][y+2]==2  ||  arr[x][y+2]==3 ||  arr[x][y+2]==4
          ||  arr[x][y+2]==6 ||arr[x][y+2]==7||arr[x][y+2]==8
        ||arr[x][y+2]==9) {
     
            movingupp = true; 
             movecountpolice++;
        }

        if(movecountpolice>=5){movecountpolice=rand()% 5; 
        
        }
    }

     }

    }





void movedemocar() {
     if (true){
int x=row2x,y=col2y;


    
    if (movingLeft && movecount<=2  ) {
        

  
  
        

        if ( x-1<0|| arr[x-1][y]==1  ||  arr[x-1][y]==2 || arr[x-1][y]==3  || arr[x-1][y]==4
         || arr[x-1][y]==5 || arr[x-1][y]==6 ||arr[x-1][y]==7 ||arr[x-1][y]==8
        ||arr[x-1][y]==9) {
          
          
            movingLeft = false; 
            movecount++;
        }
        else{ row2x -= 1;  }


    } else if(movingLeft==false && movecount<=2) {
                 
        if (    x+1>19 ||arr[x+1][y]==1  ||  arr[x+1][y]==2   ||arr[x+1][y]==3  ||arr[x+1][y]==4
        ||arr[x+1][y]==5||arr[x+1][y]==6 ||arr[x+1][y]==7||arr[x+1][y]==8
    ||arr[x+1][y]==9) {
     
            movingLeft = true; 
             movecount++;
        }
        else{ row2x += 1;  }
    }



    if (movingup && movecount>2  ) {
        

 

        if (y-1<0  || arr[x][y-1]==1  ||  arr[x][y-1]==2  ||  arr[x][y-1]==3 ||  arr[x][y-1]==4
         ||  arr[x][y-1]==5 ||  arr[x][y-1]==6   ||  arr[x][y-1]==7  ||  arr[x][y-1]==8
         ||  arr[x][y-1]==9) {
       
            movingup = false; 
            movecount++;
        }
     else{ 
   col2y -= 1;  
        }

    } 
    else if(movingup==false && movecount>2) {
        

        if (  y+1>19 ||arr[x][y+1]==1  ||  arr[x][y+1]==2  ||  arr[x][y+1]==3 ||  arr[x][y+1]==4
         ||  arr[x][y+1]==5 ||  arr[x][y+1]==6 ||arr[x][y+1]==7||arr[x][y+1]==8
        ||arr[x][y+1]==9) {
     
            movingup = true; 
             movecount++;
        }
        else{col2y += 1;}

       
        }
     if(movecount>=5){movecount=rand()% 5; 
        
    }

     }

///========================================================================================================
//=================================================================================================car2

 if (score>=0){
    int x1=row3x,y1=col3y;


    
    if (movingLeft1 && movecount1<=2  ) {
        

  
        

        if ( x1-2<0|| arr[x1-2][y1]==1  ||  arr[x1-2][y1]==2 || arr[x1-2][y1]==3  || arr[x1-2][y1]==4
         || arr[x1-2][y1]==5 || arr[x1-2][y1]==6 || arr[x1-2][y1]==7 || arr[x1-2][y1]==8
        || arr[x1-2][y1]==9) {
          
          
            movingLeft1 = false; 
            movecount1++;
        }
     else{
   row3x -= 1;  }

    } else if(movingLeft1==false && movecount1<=2) {
                
        if (    x1+2>19 ||arr[x1+2][y1]==1  ||  arr[x1+2][y1]==2   ||arr[x1+2][y1]==3  ||arr[x1+2][y1]==4
        ||arr[x1+2][y1]==5||arr[x1+2][y1]==6||arr[x1+2][y1]==7 ||arr[x1+2][y1]==8
    ||arr[x1+2][y1]==9) {
     
            movingLeft1 = true; 
             movecount1++;
        }
        else{ row3x += 1;   }
    }



    if (movingup1 && movecount1>2  ) {
        

   
        

        if (y1-2<0  || arr[x1][y1-2]==1  ||  arr[x1][y1-2]==2  ||  arr[x1][y1-2]==3 ||  arr[x1][y1-2]==4
         ||  arr[x1][y1-2]==5 ||  arr[x1][y1-2]==6  ||  arr[x1][y1-2]==7  ||  arr[x1][y1-2]==8
         ||  arr[x1][y1-2]==9) {
       
            movingup1 = false; 
            movecount1++;
        }
        else{
   col3y -= 1; }


    } else if(movingup1==false && movecount1>2) {
       
        if (  y1+2>19 ||arr[x1][y1+2]==1  ||  arr[x1][y1+2]==2  ||  arr[x1][y1+2]==3 ||  arr[x1][y1+2]==4
         ||  arr[x1][y1+2]==5 ||  arr[x1][y1+2]==6 ||  arr[x1][y1+2]==7||  arr[x1][y1+2]==8
        ||  arr[x1][y1+2]==9) {
     
            movingup1 = true; 
             movecount1++;
        }
        else{ col3y += 1;
}

      
        
        }
    
  if(movecount1>=5){movecount1=rand()% 5; }}
    //===================================================================================cc3
     if (score>=40){
    
    int x2=row4x,y2=col4y;


    
    if (movingLeft2 && movecount2<=2  ) {
        

  
   
        

        if ( x2-2<0|| arr[x2-2][y2]==1  ||  arr[x2-2][y2]==2 || arr[x2-2][y2]==3  || arr[x2-2][y2]==4
         || arr[x2-2][y2]==5 || arr[x2-2][y2]==6 || arr[x2-2][y2]==7 || arr[x2-2][y2]==8
        || arr[x2-2][y2]==9 ) {
          
          
            movingLeft2 = false; 
            movecount2++;
        }
        else{ row4x -= 1; }


    } else if(movingLeft2==false && movecount2<=2) {
                    
        if (    x2+2>19 ||arr[x2+2][y2]==1  ||  arr[x2+2][y2]==2   ||arr[x2+2][y2]==3  ||arr[x2+2][y2]==4
        ||arr[x2+2][y2]==5||arr[x2+2][y2]==6||arr[x2+2][y2]==7||arr[x2+2][y2]==8
    ||arr[x2+2][y2]==9) {
     
            movingLeft2 = true; 
             movecount2++;
        }
        else{row4x += 1;}
    }



    if (movingup2 && movecount2>2  ) {
        

  
     
        

        if (y2-1<0  || arr[x2][y2-1]==1  ||  arr[x2][y2-1]==2  ||  arr[x2][y2-1]==3 ||  arr[x2][y2-1]==4
         ||  arr[x2][y2-1]==5 ||  arr[x2][y2-1]==6  ||  arr[x2][y2-1]==7  ||  arr[x2][y2-1]==8
         ||  arr[x2][y2-1]==9) {
       
            movingup2 = false; 
            movecount2++;
        }
        else{col4y -= 1;}


    } else if(movingup2==false && movecount2>2) {
       

        if (  y2+1>19 ||arr[x2][y2+1]==1  ||  arr[x2][y2+1]==2  ||  arr[x2][y2+1]==3 ||  arr[x2][y2+1]==4
         ||  arr[x2][y2+1]==5 ||  arr[x2][y2+1]==6 ||  arr[x2][y2+1]==7 ||  arr[x2][y2+1]==8
        ||  arr[x2][y2+1]==9) {
     
            movingup2 = true; 
             movecount2++;
        }
        else{ col4y += 1;}

        if(movecount2>=5){movecount2=rand()% 5; 
        
        }
    }
     }
    
    //===================================================================================cc4
     if (score>=55){
    int x3=row5x,y3=col5y;


    
    if (movingLeft3 && movecount3<=2  ) {
        

  
 
        

        if ( x3-1<0|| arr[x3-1][y3]==1  ||  arr[x3-1][y3]==2 || arr[x3-1][y3]==3  || arr[x3-1][y3]==4
         || arr[x3-1][y3]==5 || arr[x3-1][y3]==6 ||arr[x3+1][y3]==7 ||arr[x3+1][y3]==8
        ||arr[x3+1][y3]==9) {
            
          
          
            movingLeft3 = false; 
            movecount3++;
        }
        else{  row5x -= 1;  }


    } else if(movingLeft3==false && movecount3<=2) {
               
        if (    x3+1>19 ||arr[x3+1][y3]==1  ||  arr[x3+1][y3]==2   ||arr[x3+1][y3]==3  ||arr[x3+1][y3]==4
        ||arr[x3+1][y3]==5||arr[x3+1][y3]==6||arr[x3+1][y3]==7   ||arr[x3+1][y3]==8
    ||arr[x3+1][y3]==9) {
     
            movingLeft3 = true; 
             movecount3++;
        }
        else{row5x += 1;     }
    }



    if (movingup3 && movecount3>2  ) {
        

  
   
        

        if (y3-1<0  || arr[x3][y3-1]==1  ||  arr[x3][y3-1]==2  ||  arr[x3][y3-1]==3 ||  arr[x3][y3-1]==4
         ||  arr[x3][y3-1]==5 ||  arr[x3][y3-1]==6  ||  arr[x3][y3-1]==7  ||  arr[x3][y3-1]==8
         ||  arr[x3][y3-1]==9) {
       
            movingup3 = false; 
            movecount3++;
        }
        else{ col5y -= 1; }


    } else if(movingup3==false && movecount3>2) {
       

        if (  y3+1>19 ||arr[x3][y3+1]==1  ||  arr[x3][y3+1]==2  ||  arr[x3][y3+1]==3 ||  arr[x3][y3+1]==4
         ||  arr[x3][y3+1]==5 ||  arr[x3][y3+1]==6 ||  arr[x3][y3+1]==7 ||  arr[x3][y3+1]==8 || 
          arr[x3][y3+1]==9) {
     
            movingup3 = true; 
             movecount3++;
        }
        else{ col5y += 1;}

        if(movecount3>=5){movecount3=rand()% 5; 
        
        }
    }

}  
}






void GameDisplay() {


    //=========================================================================intro to game

if(intro){
    
    glClearColor(0.7, 0.7,0.7, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

    DrawImageFile("mid.jpeg",0,0,1050,850);
 DrawBigString(290, 790,"PRESS 'S' KEY TO CONTINUE",colors[WHITE],0.2,8);

  glutSwapBuffers();
}




//=================================================================================first page
    if(game==false && intro==false){
  
glClearColor(0.7, 0.7,0.7, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

      
    
     DrawImageFile("start.jpeg",0,0,1050,850);
    
      DrawBigString(240, 500,"WELCOME  TO   -RUSH HOURS",colors[WHITE],0.2,6);

      DrawBigString(240,450,"ENTER YOUR NAME ",colors[WHITE],0.2,6);
     
      DrawBigString(240,300,"ENTER CAR COLOUR RED('R') OR YELLOW('Y')",colors[WHITE],0.2,6);
     DrawBigString(240,250,"PRESS A TO START THE GAME",colors[WHITE],0.2,6);
   
     glutSwapBuffers();
     
   
 }
 //===========================================================================================star game
 if(game && gameend==false && colorsle){
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); 

     arryclear();                 // clear arry

    DrawSquare(0,0,1100,colors[BURLY_WOOD]);
    // Display the player's score in the top-left area
    DrawBigString(850, 400, "SCORE = " + Num2Str(score), colors[BLACK],0.1,4);
     DrawBigString(850, 350, "TIME = " + Num2Str(timeleft), colors[BLACK],0.1,4);
    DrawBigString(810,100,"'Everything seems impossible",colors[RED],0.1,4);
    DrawBigString(810,50,"until it is done!'",colors[RED],0.1,4);
   
    
    for(int i=0 ; i<20 ; i++){
        for(int j =0 ; j<20 ; j++){
            int X = i * box;
            int Y = j * box;
            DrawSquare(X,Y,box,colors[WHITE]);
        }
    }
//===========================================after this apply object

for(int i=10 ; i<15 ; i++){
        
            int x = i * box;
            int y = 15 * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[i][15]=1;
            
      }


    for(int i=4 ; i<10 ; i++){
        
            int x = i * box;
            int y = 8 * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[i][8]=1;
             
        
    }
   
 for(int i=9 ; i<16 ; i++){
        
            int x = i * box;
            int y = 3 * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[i][3]=1;
            
        
        
    }


    for(int i=8 ; i<14; i++){
        
            int x = i * box;
            int y = 12 * box;
            DrawSquare(x,y,box,colors[BLACK]);
            DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[i][12]=1;
            
        
    }

      
 for(int i=5 ; i<13; i++){
        
            int x = 3 * box;
            int y = i * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[3][i]=1;
           
        
        
    }


         
 for(int i=15 ; i<20; i++){
        
            int x = i * box;
            int y = 4 * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
             arr[i][4]=1;
        
 }
     
 for(int i=5 ; i<9; i++){
        
            int x = 15 * box;
            int y = i * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[15][i]=1;
        
        
    }


    
 for(int i=4 ; i<7; i++){
    for(int j=9 ;j<13;j++){
        
            int x = i * box;
            int y = j * box;
            DrawSquare(x,y,box,colors[BLACK]);
             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
            arr[i][j]=1;
        
    }
    }


///==================boxes

    DrawSquare(18*box,16*box,box,colors[YELLOW]);
 DrawSquare(18*box+10,16*box+10,box-20,colors[ROSY_BROWN]);

            arr[18][16]=2;
   
    
   DrawSquare(7*box,4*box,box,colors[YELLOW]);
DrawSquare(7*box+10,4*box+10,box-20,colors[ROSY_BROWN]);
            arr[7][4]=2;
            
         
   DrawSquare(7*box,6*box,box,colors[YELLOW]);
 DrawSquare(7*box+10,6*box+10,box-20,colors[ROSY_BROWN]);

            arr[7][6]=2;

 DrawSquare(3*box,17*box,box,colors[YELLOW]);
DrawSquare(3*box+10,17*box+10,box-20,colors[ROSY_BROWN]);
            arr[3][17]=2;

 DrawSquare(15*box,18*box,box,colors[YELLOW]);
        DrawSquare(15*box+10,18*box+10,box-20,colors[ROSY_BROWN]);

            arr[15][18]=2;     




 DrawSquare(18*box,3*box,box,colors[YELLOW]);
 DrawSquare(18*box+10,3*box+10,box-20,colors[ROSY_BROWN]);
         arr[18][3]=2;

DrawSquare(10*box,16*box,box,colors[YELLOW]);
 DrawSquare(10*box+10,16*box+10,box-20,colors[ROSY_BROWN]);

            arr[10][16]=2;

  DrawSquare(2*box,10*box,box,colors[YELLOW]);
 DrawSquare(2*box+10,10*box+10,box-20,colors[ROSY_BROWN]);

            arr[2][10]=2;     
           

  DrawSquare(3*box,14*box,box,colors[YELLOW]);
 DrawSquare(3*box+10,14*box+10,box-20,colors[ROSY_BROWN]);

            arr[3][14]=2;  
            
            
     DrawSquare(2*box,17*box,box,colors[YELLOW]);
 DrawSquare(2*box+10,17*box+10,box-20,colors[ROSY_BROWN]);

            arr[2][17]=2;        
           

                    
     DrawSquare(2*box,5*box,box,colors[YELLOW]);
 DrawSquare(2*box+10,5*box+10,box-20,colors[ROSY_BROWN]);

            arr[2][5]=2;        
           
for(int i=0 ; i<3 ;i++){
    for(int j =0 ;j<3 ;j++){


DrawSquare(i*box,j*box,box,colors[BLACK]);
DrawSquare(i*box + 10 , j*box +10 , box-20 , colors[WHITE]);


            arr[i][j]=1;   }}  

 
        
            
            
      

  

//=============================================person and drop
if(pick==false ){
    

int  personx =(box *rx)+20;
 int persony =(box * ry)+20;


    DrawCircle(personx,persony , 20, colors[BLUE]);
    DrawCircle(personx,persony , 10, colors[YELLOW]);
    arr[rx][ry]=3;
 } 
 //===================================================p2
if(pick1==false ){
    

int  personx1 =(box *rx1)+20;
 int persony1 =(box * ry1)+20;


    DrawCircle(personx1,persony1 , 20, colors[BLUE]);
    DrawCircle(personx1,persony1 , 10, colors[YELLOW]);
    arr[rx1][ry1]=3;
 } 



//===================================================================p3
if(pick2==false ){
    

int  personx2 =(box *rx2)+20;
 int persony2 =(box * ry2)+20;


    DrawCircle(personx2,persony2 , 20, colors[BLUE]);
    DrawCircle(personx2,persony2 , 10, colors[YELLOW]);
    arr[rx2][ry2]=3;
 } 



if(pick || pick1 ||pick2){
   
    
     DrawSquare(dropx * box, dropy * box, 40, colors[GREEN]);
      DrawCircle((dropx * box)+20, (dropy * box)+20, 10, colors[BLACK]);
      arr[dropx][dropy]=4;
    }


    
  
  drawCar();

   
   
   democar();
   policecar();
   
   collisioncar();



    



    glutSwapBuffers();
}

//====================================================================================================end
 if(gameend && game ){

glClearColor(0.2, 0.2,0.2, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);


     DrawImageFile("end.jpeg",0,0,1050,850);



    if(score>=100){DrawBigString(260, 500, "YOU WIN " , colors[WHITE],0.15,4);
     }
  if(score<100){DrawBigString(260, 450, "YOU LOSS " , colors[WHITE],0.15,4);
     }
     DrawBigString(260, 300, "Score = " + Num2Str(score), colors[WHITE],0.15,4);
     

    DrawBigString(260, 250, " thanx for playing the game", colors[WHITE],0.15,4);
     



         glutSwapBuffers();

     }

}



void NonPrintableKeys(int key, int x, int y) {
  
   
    int rowx=rowX,coly=colY;
   
    if (key == GLUT_KEY_LEFT ) {
        
        rowx -- ;         // move car left


  if( rowx>=0 && arr[rowx][coly]!=1 && arr[rowx][coly]!=2  ){ rowX -= 1;}
  
        }


    else if (key == GLUT_KEY_RIGHT) {
        
        rowx ++ ;         // move car right

  if( rowx<20&&arr[rowx][coly]!=1  && arr[rowx][coly]!=2  ){ rowX += 1;}

      
    }


    else if (key == GLUT_KEY_UP) {
        
        coly ++;         // move car up

  if (  coly<20&& arr[rowx][coly]!=1   &&   arr[rowx][coly]!=2  ){ colY += 1;}

       
    }


    else if (key == GLUT_KEY_DOWN) {
       
        coly --;         // move car down

  if(coly>=0 && arr[rowx][coly]!=1 && arr[rowx][coly]!=2 ){ colY -= 1;}
  

    }
    if (arr[rowx][coly]==2){score-=2;}   //  boxes
   


      
    
    glutPostRedisplay();    // redraw the screen after the key press
}




void PrintableKeys(unsigned char key, int x, int y) {


    if(key=='s'|| key=='S'){intro=false;}

     // Press Escape (ASCII 27) to close the game
     
    if(key=='q'|| key=='Q' ){gameend=true;}
    if (key == 27) {
        exit(0);
    }
///  variale so car colour can be slect at the first

    if(colorsle){
    if(key=='a'|| key =='A'){game=true;}
    }

  if(game==false){
  if(key=='r' || key =='R'){color="red"; colorsle= true;}
  if(key=='y'|| key=='Y'){color="yellow"; colorsle =true;}
  }

if((key=='z'|| key=='Z') && gameend){restartgame();
}



//=============================================================police car
if((key=='d'|| key=='D') ){police = true;}
//===========================================================================

  if ( key==' '){
    
        if(abs( rowX-rx)<2 && abs(colY-ry)<2 && pick==false) {
            pick=true;}
        
 

   else if(  pick &&  rowX==dropx && colY==dropy){ 
        pick = false;
        

        score+=10;


         do{  dropx= rand()% 19;
  dropy=rand()% 19; }
  while(arr[dropx][dropy]==1 || arr[dropx][dropy]==2  || arr[dropx][dropy]==3 || arr[dropx][dropy]==4
 || arr[dropx][dropy]==5 || arr[dropx][dropy]==6);
  
    do{
      rx= rand()% 19;
       ry= rand()% 19;}while(arr[rx][ry]==1 || arr[rx][ry]==2|| arr[rx][ry]==3|| arr[rx][ry]==4
    || arr[rx][ry]==5|| arr[rx][ry]==6);
  
  

    }
}
//=============================================================================================p2
if ( key==' '){
    
        if(abs( rowX-rx1)<2 && abs(colY-ry1)<2 && pick1==false) {
            pick1=true;}
        
 

   else if(  pick1 &&  rowX==dropx && colY==dropy){ 
        pick1 = false;
        

        score+=10;


         do{  dropx= rand()% 19;
  dropy=rand()% 19; }
  while(arr[dropx][dropy]==1 || arr[dropx][dropy]==2  || arr[dropx][dropy]==3 || arr[dropx][dropy]==4
 || arr[dropx][dropy]==5 || arr[dropx][dropy]==6);
  
    do{
      rx1= rand()% 19;
       ry1= rand()% 19;}while(arr[rx1][ry1]==1 || arr[rx1][ry1]==2|| arr[rx1][ry1]==3|| arr[rx1][ry1]==4
    || arr[rx1][ry1]==5|| arr[rx1][ry1]==6);
  
  

    }
}
//===============================================================================================p3
if ( key==' '){
    
        if(abs( rowX-rx2)<2 && abs(colY-ry2)<2 && pick2==false) {
            pick2=true;}
        
 

   else if(  pick2 &&  rowX==dropx && colY==dropy){ 
        pick2 = false;
        

        score+=10;


         do{  dropx= rand()% 19;
  dropy=rand()% 19; }
  while(arr[dropx][dropy]==1 || arr[dropx][dropy]==2  || arr[dropx][dropy]==3 || arr[dropx][dropy]==4
 || arr[dropx][dropy]==5 || arr[dropx][dropy]==6);
  
    do{
      rx2= rand()% 19;
       ry2= rand()% 19;}while(arr[rx2][ry2]==1 || arr[rx2][ry2]==2|| arr[rx2][ry2]==3|| arr[rx2][ry2]==4
    || arr[rx2][ry2]==5|| arr[rx2][ry2]==6);
  
  

    }
}






 glutPostRedisplay();
   }



void Timer(int unused) {
if (score<=45){
    // Move the demo car back and forth automatically///============= use score<=45 as it will glitch   
    demospeed++;
    if(demospeed>=3){
    movedemocar();
demospeed=0;}}


if (score>45){
 movedemocar();}





   if(game){
  counttime++;
  if(counttime==10){counttime=0;timeleft--;}
  if(timeleft<=0){gameend=true;}
    if(score>=100){gameend=true;}


   }

  
  movepolicecar();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick

}


void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)



    system("pkill mpg123; mpg123 -q -l 0 song1.mp3 &");
glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_CONTINUE_EXECUTION);
glutCloseFunc([]{ system("pkill mpg123"); });
glutMainLoop();
system("pkill mpg123");

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    

    return 0;
}
////1=buildings
//2= boxes
// 3=person
//4 = drop position
///   5= car main
 // 6 ,7,8,9= demo car;
//14 dec 2026
//=============================real///

//ideas  ::::
//add the trsffic warden when score reach to 85,90,75
// add in colllision fuction that when it hit to the car our car respawn on the starting condition 14,3







////////car apni ki movement jo ha wo non printable key ma ha
//   0------------------670
//   .                    .
//   .                    .
//   .                    . 
//   .                    .
//   .800..................
// is tarah ha

//and boxes are made of 40 size 20*20 grid


//democar:================
// made in the draw fuction 
//move in movedemocar  function 
///condition are set so the car do not hit other obstacles or the car 
/// there is a glitch that when car hit to demo car it respawn and due to its previous  condition  
//  it some time climb slightly to the object 
// car ki apas ma collision ma condition change karo tu apse ma match nahi honge




// collision 
// movement
// function bno

// mainfuel 
