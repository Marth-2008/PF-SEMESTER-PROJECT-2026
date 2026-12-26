//##################################################################################
// #################################################################################.


// NAME : MUHAMMAD TOQEER AKBAR
// REG NO: 260201031
// CLASS: CS-07-B

// SMESTER PROJECT 2026 OF PF SUBMMITED TO "SIR MUHAMMAD USMAN KHAN"


//###################################################################################
//###################################################################################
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
#include <fstream>   // for reading and writing highscores.txt

using namespace std;
  // I HAVE MENTION IN CODE WHERE I TAKE HELP FROM THE CLAUD FOR UNDERSTANDINHG OR
//  CREATING ADDITIONAL FUNCTION

 int demospeed=0;                     // controlling speed in the time function for demo car
 int dropcount = 1;               ///  counting drop of passenger
 

bool builtcomplete= false;                 // so first build board complete then in main we give value to pessenger
bool builtcomplete2= false;

// bool intro=true;                           //// variable for the first  page shown
bool intro=false; 

bool game=false;
bool gameend =false;
string color;    //////car color red or yellow
int arr[20][20]={};
int box = 40;              // size of box in pixel
int score = 0;              // initial score
//=========================================== fuel in car and time
 int fueluse=150;
 int fuelcount=0;

int counttime=0;                              //for the time in game
 int timeleft=180;
  
/// =====================================control the movement bool
bool OnePersonCar = false;     //   use so one person in car can stay
bool movingLeft = true,movingup=false;
bool movingLeft1 = true,movingup1=false;     
bool movingLeft2 = true,movingup2=false;
bool movingLeft3 = true,movingup3=false;
/// ==================================   for pick and drop of person

bool pick =false;
bool pick1 =false;
bool pick2 =false;
bool pick3 =false;

 int arry[20][20]={};

int rx,ry;                      //     for the person
int rx1,ry1;
int rx2,ry2;
int rx3,ry3;
int dropx,dropy;               ////    drop position

int colY=19 , rowX=0;          ///     for main car location

 int col2y=14,row2x=13;        ///     demo car four location
 int col3y=14,row3x=13;
 int col4y=14,row4x=13;
 int col5y=14,row5x=13;

//  int col2y,row2x;        ///     demo car four location random
//  int col3y,row3x;
//  int col4y,row4x;
//  int col5y,row5x;
 
 
int movecount=0;               //for changing movement of car
int movecount1=0;              //for changing movement of car
int movecount2=0;              //for changing movement of car
int movecount3=0;              //for changing movement of car

//============================================ player name and leaderboard  and i take help from the claud
// FOR MAKING LEADER BOARD ONLY
string playerName = "";
bool nameEntered = false;
bool showLeaderboard = false;
bool scoreSaved = false;

string highScoreNames[5] = {"", "", "", "", ""};
int highScores[5] = {0, 0, 0, 0, 0};
int highScoreTimes[5] = {0, 0, 0, 0, 0};


void LoadHighScores() {
    ifstream file("highscores.txt");
    if(!file) {
        return;
    }

    for(int i = 0; i < 5; i++) {
        highScoreNames[i] = "";
        highScores[i] = 0;
        highScoreTimes[i] = 0;
    }

    for(int i = 0; i < 5 && file >> highScoreNames[i] >> highScores[i] >> highScoreTimes[i]; i++) {
    }
    file.close();
}
string TimeText(int seconds) {
    int minutes = seconds / 60;
    int remainingSeconds = seconds % 60;
    string result = Num2Str(minutes);
    if(minutes < 10) {
        result = "0" + result;
    }
    result += ":";
    if(remainingSeconds < 10) {
        result += "0";
    }
    result += Num2Str(remainingSeconds);
    return result;
}
void SaveHighScore() {
    if(scoreSaved) {
        return;
    }
    scoreSaved = true;

    if(playerName == "") {
        playerName = "Player";
    }

    int completionTime = 180 - timeleft;

    int position = 5;
    for(int i = 0; i < 5; i++) {
        if(highScoreNames[i] == "" || score > highScores[i] ||
           (score == highScores[i] && completionTime < highScoreTimes[i])) {
            position = i;
            break;
        }
    }

    if(position < 5) {
        for(int i = 4; i > position; i--) {
            highScoreNames[i] = highScoreNames[i - 1];
            highScores[i] = highScores[i - 1];
            highScoreTimes[i] = highScoreTimes[i - 1];
        }
        highScoreNames[position] = playerName;
        highScores[position] = score;
        highScoreTimes[position] = completionTime;

        ofstream file("highscores.txt");
        for(int i = 0; i < 5; i++) {
            if(highScoreNames[i] != "") {
                file << highScoreNames[i] << " " << highScores[i] << " " << highScoreTimes[i] << endl;
            }
        }
        file.close();
    }
}

///==================for sting size and image rendering this function is made by claud

GLuint GetTexture(const char* filename)
{
    static map<string, GLuint> cache;
    auto cached = cache.find(filename);
    if (cached != cache.end()) return cached->second;

    FREE_IMAGE_FORMAT fif = FreeImage_GetFileType(filename, 0);
    if (fif == FIF_UNKNOWN) fif = FreeImage_GetFIFFromFilename(filename);
    if (fif == FIF_UNKNOWN) {
        cerr << "Unable to determine image format: " << filename << endl;
        cache[filename] = 0;
        return 0;
    }

    FIBITMAP* dib = FreeImage_Load(fif, filename);
    if (!dib) {
        cerr << "Unable to load image: " << filename << endl;
        cache[filename] = 0;
        return 0;
    }

    FIBITMAP* dib32 = FreeImage_ConvertTo32Bits(dib);
    if (!dib32) {
        cerr << "Unable to convert image to 32-bit: " << filename << endl;
        FreeImage_Unload(dib);
        cache[filename] = 0;
        return 0;
    }

    int w = FreeImage_GetWidth(dib32);
    int h = FreeImage_GetHeight(dib32);
    BYTE* data = FreeImage_GetBits(dib32);
    if (w <= 0 || h <= 0 || !data) {
        cerr << "Image has invalid dimensions or data: " << filename << endl;
        FreeImage_Unload(dib32);
        FreeImage_Unload(dib);
        cache[filename] = 0;
        return 0;
    }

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

    glPushAttrib(GL_COLOR_BUFFER_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, tex);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + width, y);
    glTexCoord2f(1, 1); glVertex2f(x + width, y + height);
    glTexCoord2f(0, 1); glVertex2f(x, y + height);
    glEnd();
    glPopAttrib();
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

inline void DrawCenteredBigString(float y, string str, float* color, float size, float set) {
    float textWidth = str.length() * 119.0 * size;
    float x = (1050.0 - textWidth) / 2.0;
    DrawBigString(x, y, str, color, size, set);
}

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
 
//========================================================================================================
  //   ======================================game all logics main start from here 
  
  
void randomno(int &x ,int &y);   // declaration only 

void arryclear(){
    // when code run again it will vanish privious old values
    for( int i =0 ;i<20 ; i++){
        for( int j= 0 ; j < 20; j++){
            arr[i][j]=0;
        }
    }
}

void drawCar() {
    // DrawSquare(rowX * box, colY * box, 40, colors[GREEN]);
  
   int carX = rowX * box;
   int carY = colY * box;
 arr[rowX][colY]=5;

 

if(color=="red" ){
 DrawSquare(carX, carY,40,  colors[RED]);}
 if(color=="yellow" ){ DrawSquare(carX, carY,40,  colors[YELLOW]);}

    DrawSquare(carX+12,carY+20,20,colors[BLACK]);//roof

    DrawCircle(carX+9,carY,5,colors[BLACK]);//tyre

    DrawCircle(carX +35,carY,5,colors[BLACK]);//tyre

    DrawString(carX+8,carY+10,"T",colors[BLACK]);//string

   
}

void collisioncar(){

if(gameend==false){

//======================================================================car collision cheak

    if(arr[rowX][colY] ==arr[row2x][col2y] && dropcount>=3 ){      
        if(color =="red") {score-=3;}   // planties according to game discription
        else{score-=2;}
   
randomno(row2x,col2y);}  ///for generating random cordinates for the car
   //===============================================cccc2
 
 
   if(arr[rowX][colY] ==arr[row3x][col3y]  && dropcount>=5){      
    if(color =="red") {score-=3;}
        else{score-=2;}
   
   
randomno(row3x,col3y);}

  ////==========================================================car 3

   if(arr[rowX][colY] ==arr[row4x][col4y]  && dropcount>=7){      
    if(color =="red") {score-=3;}
        else{score-=2;}
   
   
    
randomno(row4x,col4y);}
   
//=====================================================================================car4
 if(arr[rowX][colY] ==arr[row5x][col5y]  && dropcount>=9){      
    if(color =="red") {score-=3;}
        else{score-=2;}
   
   
    
randomno(row5x,col5y);}
  
//======================================================================person collision cheak
  ///====================================================================person no 1
    if(  arr[rowX][colY] == arr[rx][ry] && pick==false){       score-=5;
    
          

  randomno(rx,ry);
  }
//====================================================person no2
if(  arr[rowX][colY] == arr[rx1][ry1] && pick1==false){       score-=5;
    
     
randomno(rx1,ry1);
  
  
  }

//======================================================================person no3
if(  arr[rowX][colY] == arr[rx2][ry2] && pick2==false){       score-=5;
    
     
    randomno(rx2,ry2);
  }
//===========================================================================person no4 

//======================================================================person no3
if(  arr[rowX][colY] == arr[rx3][ry3] && pick3==false){       score-=5;
    
     
    randomno(rx3,ry3);
  }
}
}

 void DemoCarBuild(int &car2x,int &car2y){
    
// this function is created so we donot need to write all this in below democar 
 DrawSquare(car2x, car2y,40,  colors[BLUE]);   // main body box

    DrawSquare(car2x+12,car2y+20,20,colors[BLACK]);//roof

    DrawCircle(car2x+9,car2y,5,colors[BLACK]);//tyre

    DrawCircle(car2x +35,car2y,5,colors[BLACK]);//tyre

    DrawString(car2x+8,car2y+10," car",colors[BLACK]);//string

  }

void democar(){
    //=======================================car 1 built
  if (dropcount>=3){
    
    int car2x = (row2x * box);
int car2y = (col2y * box);    // let cell is 4 it multipy by 40 and so car spawn on 120 pixcel
 arr[row2x][col2y]=6;           // storing cell in the array

DemoCarBuild(car2x,car2y);}            // call above funtion for crating car ..

    //=======================car 2 built
   if (dropcount>=5){
    int car3x = (row3x * box);
int car3y = (col3y * box);
 arr[row3x][col3y]=7;
 DemoCarBuild(car3x,car3y);}

//=====================================================car 3 built
 if (dropcount>=7){

 int car4x = (row4x * box);
int car4y = (col4y * box);
 arr[row4x][col4y]=8;

DemoCarBuild(car4x,car4y);}
//===================================================car 4 built
 if (dropcount>=9){
int car5x = (row5x * box);
int car5y = (col5y * box);
 arr[row5x][col5y]=9;
 DemoCarBuild(car5x,car5y);


}

}

void movedemocar() {
     
 if (dropcount>=3){
int x=row2x,y=col2y;

// VARIABLE  movecount is use for logic to change diraction of car after some motion
// after some due to random fuction at the bottum it can not be pridicted
    
    if (movingLeft && movecount<=2  ) {
        
        if ( x-1<0|| arr[x-1][y]==1  ||  arr[x-1][y]==2 || arr[x-1][y]==3  || arr[x-1][y]==4
         || arr[x-1][y]==5 || arr[x-1][y]==6 ||arr[x-1][y]==7 ||arr[x-1][y]==8
        ||arr[x-1][y]==9) {
          /// condition cheak before moving  so avoid collision 
          
            movingLeft = false; 
            movecount++;     // count the movement 
        }
        else{ row2x -= 1;  }    // no obstacle in the way it move 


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
     if(movecount>=5){movecount=rand()% 5;   // now generate random number  for the movement
        
    }
 }

///========================================================================================================
//=======================================================================================car2

 if (dropcount>=5){
    int x1=row3x,y1=col3y;


    
    if (movingLeft1 && movecount1<=2  ) {
        

  
        

        if ( x1-1<0|| arr[x1-1][y1]==1  ||  arr[x1-1][y1]==2 || arr[x1-1][y1]==3  || arr[x1-1][y1]==4
         || arr[x1-1][y1]==5 || arr[x1-1][y1]==6 || arr[x1-1][y1]==7 || arr[x1-1][y1]==8
        || arr[x1-1][y1]==9) {
          
          
            movingLeft1 = false; 
            movecount1++;
        }
     else{ row3x -= 1;  }

    } else if(movingLeft1==false && movecount1<=2) {
                
        if (    x1+1>19 ||arr[x1+1][y1]==1  ||  arr[x1+1][y1]==2   ||arr[x1+1][y1]==3  ||arr[x1+1][y1]==4
        ||arr[x1+1][y1]==5||arr[x1+1][y1]==6||arr[x1+1][y1]==7 ||arr[x1+1][y1]==8
    ||arr[x1+1][y1]==9) {
     
            movingLeft1 = true; 
             movecount1++;
        }
        else{ row3x += 1;   }
    }



    if (movingup1 && movecount1>2  ) {
        

   
        

        if (y1-1<0  || arr[x1][y1-1]==1  ||  arr[x1][y1-1]==2  ||  arr[x1][y1-1]==3 ||  arr[x1][y1-1]==4
         ||  arr[x1][y1-1]==5 ||  arr[x1][y1-1]==6  ||  arr[x1][y1-1]==7  ||  arr[x1][y1-1]==8
         ||  arr[x1][y1-1]==9) {
       
            movingup1 = false; 
            movecount1++;
        }
        else{
   col3y -= 1; }


    } else if(movingup1==false && movecount1>2) {
       
        if (  y1+1>19 ||arr[x1][y1+1]==1  ||  arr[x1][y1+1]==2  ||  arr[x1][y1+1]==3 ||  arr[x1][y1+1]==4
         ||  arr[x1][y1+1]==5 ||  arr[x1][y1+1]==6 ||  arr[x1][y1+1]==7||  arr[x1][y1+1]==8
        ||  arr[x1][y1+1]==9) {
     
            movingup1 = true; 
             movecount1++;
        }
        else{ col3y += 1;
}

      
        
        }
    
  if(movecount1>=5){movecount1=rand()% 5; }}


    //===================================================================================car 3
     if (dropcount>=7){
    
    int x2=row4x,y2=col4y;


    
    if (movingLeft2 && movecount2<=2  ) {
        

  
   
        

        if ( x2-1<0|| arr[x2-1][y2]==1  ||  arr[x2-1][y2]==2 || arr[x2-1][y2]==3  || arr[x2-1][y2]==4
         || arr[x2-1][y2]==5 || arr[x2-1][y2]==6 || arr[x2-1][y2]==7 || arr[x2-1][y2]==8
        || arr[x2-1][y2]==9 ) {
          
          
            movingLeft2 = false; 
            movecount2++;
        }
        else{ row4x -= 1; }


    } else if(movingLeft2==false && movecount2<=2) {
                    
        if (    x2+1>19 ||arr[x2+1][y2]==1  ||  arr[x2+1][y2]==2   ||arr[x2+1][y2]==3  ||arr[x2+1][y2]==4
        ||arr[x2+1][y2]==5||arr[x2+1][y2]==6||arr[x2+1][y2]==7||arr[x2+1][y2]==8
    ||arr[x2+1][y2]==9) {
     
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
    
    //===================================================================================car4
     if (dropcount>=9){
    int x3=row5x,y3=col5y;


    
    if (movingLeft3 && movecount3<=2  ) {
        

  
 
        

        if ( x3-1<0|| arr[x3-1][y3]==1  ||  arr[x3-1][y3]==2 || arr[x3-1][y3]==3  || arr[x3-1][y3]==4
         || arr[x3-1][y3]==5 || arr[x3-1][y3]==6 ||arr[x3-1][y3]==7 ||arr[x3-1][y3]==8
        ||arr[x3-1][y3]==9) {
            
          
          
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
    }}
  

}  

void build(){
   static int n,c,v,b;
   static bool random =false;
    if(!random){

        n=rand()% 5;
          v=rand()%17;  c=7+rand()% 5;
          n=rand()% 8;
       random=true;
    }

              
for(int i=16 ; i<18 ;i++){
    for(int j=n  ;j<c ;j++){
 DrawImageFile("44.jpeg",i*box,j*box,40,40);
            arr[i][j]=1;   }}  



    for(int i=3 ; i<8 ;i++){
    for(int j=n  ;j<c ;j++){
 DrawImageFile("44.jpeg",i*box,j*box,40,40);
 arr[i][j]=1;   }}  




for(int i=14 ; i<17 ;i++){
    for(int j=n  ;j<c ;j++){
 DrawImageFile("44.jpeg",j*box,i*box,40,40);
         arr[j][i]=1;   }}  





            for(int i=14 ; i<17 ;i++){
    for(int j=n  ;j<c ;j++){
 DrawImageFile("44.jpeg",i*box,j*box,40,40);
            arr[i][j]=1;   }}  







            
}

void GameDisplay() {



//=================================================================================first page
    if(game==false){
  
glClearColor(0.7, 0.7,0.7, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

     DrawImageFile("start.jpeg",0,0,1050,850);

    if(showLeaderboard) {
        // Dark centered panel makes the leaderboard visible on every background.
        float leaderboardPanel[] = {0.12f, 0.12f, 0.18f};
        DrawRectangle(180, 110, 690, 610, leaderboardPanel);

        DrawCenteredBigString(700, "TOP 5 HIGH SCORES", colors[GOLD], 0.18, 7);

        for(int i = 0; i < 5; i++) {
            if(highScoreNames[i] != "") {
                string line = Num2Str(i + 1) + ". " + highScoreNames[i] +
                              "  Score:" + Num2Str(highScores[i]) +
                              "  Time:" + TimeText(highScoreTimes[i]);
                DrawCenteredBigString(610 - i * 70, line, colors[WHITE], 0.10, 5);
            }
            else {
                DrawCenteredBigString(610 - i * 70,
                                      Num2Str(i + 1) + ". No player yet",
                                      colors[LIGHT_STEEL_BLUE], 0.10, 5);
            }
        }
        DrawCenteredBigString(150, "PRESS 'B' TO GO BACK", colors[WHITE], 0.12, 5);
    }
    else {
        DrawBigString(240, 500,"WELCOME  TO   -RUSH HOURS",colors[WHITE],0.2,6);

        if(!nameEntered) {
            DrawBigString(240,450,"TYPE YOUR NAME:",colors[WHITE],0.15,6);
            DrawBigString(240,400,playerName + "_",colors[GOLD],0.16,6);
            DrawBigString(240,350,"PRESS ENTER WHEN NAME IS READY",colors[LIGHT_STEEL_BLUE],0.10,5);
        }
        else {
            DrawBigString(240,450,"PLAYER: " + playerName,colors[WHITE],0.15,6);
            DrawBigString(240,300,"ENTER CAR COLOUR 'R','Y','T'(red,yellow,random)",colors[WHITE],0.16,6);
           }

        DrawBigString(240,200,"PRESS 'L' TO VIEW LEADERBOARD",colors[LIGHT_STEEL_BLUE],0.11,5);
    }
   
     glutSwapBuffers();
     
   
 }
 //===========================================================================================star game
 if(game && gameend==false ){
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); 

     arryclear();                 // clear arry

    DrawSquare(0,0,1100,colors[BURLY_WOOD]);
     float panelColor[] = {0.12f, 0.18f, 0.26f};    // for the colour
     DrawRectangle(800,0,300,850,panelColor);
     DrawRectangle(0,800,1100,50,panelColor);
    // Display the player's score in the top-left area
    DrawBigString(810, 735, "ON THE ROAD", colors[GOLD],0.13,6);
    DrawBigString(810, 685, "Stay focused,", colors[LIGHT_STEEL_BLUE],0.09,4);
    DrawBigString(810, 650, "enjoy the ride.", colors[LIGHT_STEEL_BLUE],0.09,4);
    DrawBigString(810, 400, "SCORE = " + Num2Str(score), colors[GOLD],0.15,7);
     DrawBigString(810, 350, "TIME = " + Num2Str(timeleft), colors[LIGHT_STEEL_BLUE],0.12,6);
      DrawBigString(810, 300, "Fuel Left = " + Num2Str(fueluse)+" L", colors[LIGHT_STEEL_BLUE],0.12,6);
    DrawBigString(810,100,"'Everything seems impossible",colors[LIGHT_STEEL_BLUE],0.1,5);
    DrawBigString(810,50,"until it is done!'",colors[LIGHT_STEEL_BLUE],0.1,5);
   
    
    for(int i=0 ; i<20 ; i++){
        for(int j =0 ; j<20 ; j++){
            int X = i * box;
            int Y = j * box;
            DrawSquare(X,Y,box,colors[WHITE]);
        }
    }
// //===========================================after this apply object

// for(int i=10 ; i<15 ; i++){
        
//             int x = i * box;
//             int y = 15 * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[i][15]=1;
//          }


//     for(int i=4 ; i<10 ; i++){
        
//             int x = i * box;
//             int y = 8 * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[i][8]=1;
//     }
        
    
   
//  for(int i=9 ; i<16 ; i++){
        
//             int x = i * box;
//             int y = 3 * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[i][3]=1;      
//     }


//     for(int i=8 ; i<14; i++){
        
//             int x = i * box;
//             int y = 12 * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//             DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[i][12]=1;
//              }

      
//  for(int i=5 ; i<13; i++){
        
//             int x = 3 * box;
//             int y = i * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[3][i]=1; }


         
//  for(int i=15 ; i<20; i++){
        
//             int x = i * box;
//             int y = 4 * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//              arr[i][4]=1;
//  }
     
//  for(int i=5 ; i<9; i++){
        
//             int x = 15 * box;
//             int y = i * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[15][i]=1;
//          }
 
//  for(int i=4 ; i<7; i++){
//     for(int j=9 ;j<13;j++){
        
//             int x = i * box;
//             int y = j * box;
//             DrawSquare(x,y,box,colors[BLACK]);
//              DrawSquare(x+10,y+10,box-20,colors[WHITE]);
//             arr[i][j]=1; }
//     }


    //==========================================
    // =======================================
    //==================================




///==================boxes

//     DrawSquare(18*box,16*box,box,colors[YELLOW]);
//  DrawSquare(18*box+10,16*box+10,box-20,colors[ROSY_BROWN]);

//             arr[18][16]=2;
   
    
//    DrawSquare(7*box,4*box,box,colors[YELLOW]);
// DrawSquare(7*box+10,4*box+10,box-20,colors[ROSY_BROWN]);
//             arr[7][4]=2;
            
         
//    DrawSquare(7*box,6*box,box,colors[YELLOW]);
//  DrawSquare(7*box+10,6*box+10,box-20,colors[ROSY_BROWN]);

//             arr[7][6]=2;

//  DrawSquare(3*box,17*box,box,colors[YELLOW]);
// DrawSquare(3*box+10,17*box+10,box-20,colors[ROSY_BROWN]);
//             arr[3][17]=2;

//  DrawSquare(15*box,18*box,box,colors[YELLOW]);
//         DrawSquare(15*box+10,18*box+10,box-20,colors[ROSY_BROWN]);

//             arr[15][18]=2;     




//  DrawSquare(18*box,3*box,box,colors[YELLOW]);
//  DrawSquare(18*box+10,3*box+10,box-20,colors[ROSY_BROWN]);
//          arr[18][3]=2;

// DrawSquare(10*box,16*box,box,colors[YELLOW]);
//  DrawSquare(10*box+10,16*box+10,box-20,colors[ROSY_BROWN]);

//             arr[10][16]=2;

//   DrawSquare(2*box,10*box,box,colors[YELLOW]);
//  DrawSquare(2*box+10,10*box+10,box-20,colors[ROSY_BROWN]);

//             arr[2][10]=2;     
           

//   DrawSquare(3*box,14*box,box,colors[YELLOW]);
//  DrawSquare(3*box+10,14*box+10,box-20,colors[ROSY_BROWN]);

//             arr[3][14]=2;  
            
            
//      DrawSquare(2*box,17*box,box,colors[YELLOW]);
//  DrawSquare(2*box+10,17*box+10,box-20,colors[ROSY_BROWN]);

//             arr[2][17]=2; 

          
           
// for(int i=0 ; i<3 ;i++){
//     for(int j =0 ;j<3 ;j++){


// DrawSquare(i*box,j*box,box,colors[BLACK]);
// DrawSquare(i*box + 10 , j*box +10 , box-20 , colors[WHITE]);


//             arr[i][j]=1;   }}  


//=============================================person and drop
if(pick==false ){
    

// int  personx =(box *rx)+20;
//  int persony =(box * ry)+20;


    // DrawCircle(personx,persony , 20, colors[BLUE]);
    // DrawCircle(personx,persony , 10, colors[YELLOW]);

int  personx =(box *rx);
 int persony = (box * ry);
 DrawImageFile("doramon1.jpeg",personx,persony,40,40);
    
    arr[rx][ry]=3;
 } 
 //===================================================p2
if(pick1==false ){
    

// int  personx1 =(box *rx1)+20;
//  int persony1 =(box * ry1)+20;


//    DrawImageFile("doramon.jpeg",personx1,persony1,40,40);
    // DrawCircle(personx1,persony1 , 20, colors[BLUE]);
    // DrawCircle(personx1,persony1 , 10, colors[YELLOW]);
     int  personx1 =(box *rx1);
 int persony1 =(box * ry1);
  DrawImageFile("doramon1.jpeg",personx1,persony1,40,40);
    

    arr[rx1][ry1]=3;
 } 

//===================================================================p3
if(pick2==false ){
    

// int  personx2 =(box *rx2)+20;
//  int persony2 =(box * ry2)+20;


    // DrawCircle(personx2,persony2 , 20, colors[BLUE]);
    // DrawCircle(personx2,persony2 , 10, colors[YELLOW]);

int  personx2 =(box *rx2);
 int persony2 =(box * ry2);


     DrawImageFile("doramon1.jpeg",personx2,persony2,40,40);
    
    arr[rx2][ry2]=3;
 } 
 if(pick3==false ){
    

// int  personx3 =(box *rx3)+20;
//  int persony3 =(box * ry3)+20;


//     DrawCircle(personx3,persony3 , 20, colors[BLUE]);
//     DrawCircle(personx3,persony3 , 10, colors[YELLOW]);

int  personx3 =(box *rx3);
 int persony3 =(box * ry3);


     DrawImageFile("doramon1.jpeg",personx3,persony3,40,40);
    
    arr[rx3][ry3]=3;
 } 


if(pick || pick1 ||pick2 || pick3){
   
    
    //  DrawSquare(dropx * box, dropy * box, 40, colors[GREEN]);
    //   DrawCircle((dropx * box)+20, (dropy * box)+20, 10, colors[BLACK]);
    DrawImageFile("drop2.jpeg",dropx*box,dropy*box,40,40);
      arr[dropx][dropy]=4;
   
    }

///=================================================================endding game on fuel '
    if(fueluse==0){gameend=true;}
  
  drawCar();   
   democar();
 build();
 

 ///========================================for random obstacles//============
           //=======================================

           if(!builtcomplete2){  // for increasing the number of block
    for(int j=0;j<270;j++){
        int r=0,y=0;
        randomno(r,y);
                    
    

            arry[r][y]=34;   

    
} builtcomplete2=true;}



for(int i=1;i < 19 ; i++){
    for(int j=1 ; j< 19; j++){
        
        if(i%2==0 && j%2==0 ){

  if(arry[i][j]==34){
//      DrawSquare(i*box,j*box,box,colors[RED]);
//  DrawSquare(i*box+10,j*box+10,box-20,colors[ROSY_BROWN]);

if(j<=10){
DrawImageFile("45.jpeg",i*box,j*box,40,40);}       // for random slection of obstacles
else if(j<=15){DrawImageFile("45.jpeg",i*box,j*box,40,40);}
else {DrawImageFile("45.jpeg",i*box,j*box,40,40);}
    
            arr[i][j]=2; }   }

         }}


   //===============================================initial value of person and drop
   if(!builtcomplete){
    //for the person
randomno(dropx,dropy);
randomno(rx,ry);
randomno(rx1,ry1);
 randomno(rx2,ry2);
  randomno(rx3,ry3);
//    for demo cars
// randomno(col2y,row2x);
// randomno(col3y,row3x);
// randomno(col4y,row4x);
// randomno(col5y,row5x);
 
 

  }


   builtcomplete = true;   // now the upper case will not work will not work

  collisioncar();
  

    glutSwapBuffers();
}

//====================================================================================================end
 if(gameend && game ){

glClearColor(0.2, 0.2,0.2, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    LoadHighScores();
    SaveHighScore();

     DrawImageFile("end.jpeg",0,0,1050,850);



    if(score>=100){DrawBigString(260, 500, "YOU WIN " , colors[WHITE],0.15,4);
     }
  if(score<100){DrawBigString(260, 450, "YOU LOSS " , colors[WHITE],0.15,4);
     }
     DrawBigString(260, 300, "Score = " + Num2Str(score), colors[WHITE],0.15,4);
      DrawBigString(260, 200, "FUEL CONSUMED :  " + Num2Str(abs(fueluse-150))+ " L", colors[WHITE],0.15,4);
     


    DrawBigString(260, 250, " thanx for playing the game", colors[WHITE],0.15,4);

         glutSwapBuffers();

     }

}

void NonPrintableKeys(int key, int x, int y) {

  
   if(gameend==false){           /// so the game not change when win or loss
    
    int rowx=rowX,coly=colY;                   ////for cheaking future movement
   
    if (key == GLUT_KEY_LEFT ) {
        
        rowx -- ;         // move car left


  if( rowx>=0 && arr[rowx][coly]!=1 && arr[rowx][coly]!=2  ){ rowX -= 1; fuelcount++;}
  
        }


    else if (key == GLUT_KEY_RIGHT) {
        
        rowx ++ ;         // move car right

  if( rowx<20&&arr[rowx][coly]!=1  && arr[rowx][coly]!=2  ){ rowX += 1;fuelcount++;}

      
    }


    else if (key == GLUT_KEY_UP) {
        
        coly ++;         // move car up

  if (  coly<20&& arr[rowx][coly]!=1   &&   arr[rowx][coly]!=2  ){ colY += 1;fuelcount++;}

       
    }


    else if (key == GLUT_KEY_DOWN) {
       
        coly --;         // move car down

      
  if(coly>=0 && arr[rowx][coly]!=1 && arr[rowx][coly]!=2 ){ colY -= 1;fuelcount++;}
  

    }
     //==================================================================  collision and fuel 

    ////======================================box collision
    if (arr[rowx][coly]==2){                       //  boxes

        if(color =="red") {score-=2;}
        else{score-=4;}
   
    }   
    //======================================for fuel here 
      if(fuelcount>=4){fuelcount = 0;fueluse--;}
   


}
    
    glutPostRedisplay();    // redraw the screen after the key press
}

void PrintableKeys(unsigned char key, int x, int y) {
    // The player types a name before choosing a taxi colour.
    if(game==false && intro==false) {
       if((key=='l' || key=='L') && nameEntered) {
           showLeaderboard = true;
       }
       if(key=='b' || key=='B') {
           showLeaderboard = false;
       }

       if(!showLeaderboard && !nameEntered) {
           if(key == 13) {
               if(playerName != "") {
                   nameEntered = true;
               }
           }
           else if(key == 8) {
               if(playerName.length() > 0) {
                   playerName.erase(playerName.length() - 1);
               }
           }
           else if(playerName.length() < 12 &&
                   ((key >= 'a' && key <= 'z') ||
                    (key >= 'A' && key <= 'Z') ||
                    (key >= '0' && key <= '9'))) {
               playerName += key;
           }
       }
    }

   


    
     if(game && gameend==false){
    if(key=='q'|| key=='Q'  ){gameend=true;}}
    if (key == 27) {
        exit(0);
    }
// the game will start for slecting colour after entring name

  if(game==false && intro==false && nameEntered && !showLeaderboard){
    
  if(key=='r' || key =='R'){color="red"; game=true;}
  if(key=='y'|| key=='Y'){color="yellow"; game=true;}

  // for random colour slection  in the game

  if(key=='t'|| key=='T'){
     int random;
    random=rand()%2;
    if (random==1){color="yellow";}
       else{color="red";}
     
    game=true;}
     
  
  }

//=========================================================================== pick and drop
if(gameend==false){
  if ( key==' ' ){
    
        if(abs( rowX-rx)<2 && abs(colY-ry)<2 && pick==false && OnePersonCar == false) {
            pick=true;
        OnePersonCar=true;   }// so the car canot pick the 2 person when both are close 
        
 

   else if(  pick &&  rowX==dropx && colY==dropy){ 
        pick = false;
        

        score+=10;
        dropcount++;            // for counting passenger so car and their speed can adjust accordingly
        OnePersonCar=false;     // after drop passenger can be pick again
        

   randomno(dropx,dropy);   // generate random position of passenger and drop position
   randomno(rx,ry);

    }
}
//=============================================================================================p2
if ( key==' '){
    
        if(abs( rowX-rx1)<2 && abs(colY-ry1)<2 && pick1==false && OnePersonCar == false) {
            pick1=true;
        OnePersonCar=true;   }
        
   else if(  pick1 &&  rowX==dropx && colY==dropy){ 
        pick1 = false;
        
        score+=10;
        dropcount++;
        OnePersonCar=false;

   randomno(dropx,dropy);
   randomno(rx1,ry1);
 }
}
//===============================================================================================p3
if ( key==' ' ){
    
        if(abs( rowX-rx2)<2 && abs(colY-ry2)<2 && pick2==false && OnePersonCar == false) {
            pick2=true;
        OnePersonCar=true;   }
        
 

   else if(  pick2 &&  rowX==dropx && colY==dropy){ 
        pick2 = false;
        

        score+=10;
        dropcount++;
        OnePersonCar=false;

   randomno(dropx,dropy);
   randomno(rx2,ry2);
    }
}


//==============================================================================p4
if ( key==' ' ){
    
        if(abs( rowX-rx3)<2 && abs(colY-ry3)<2 && pick3==false && OnePersonCar == false) {
            pick3=true;
        OnePersonCar=true;   }
        
 

   else if(  pick3 &&  rowX==dropx && colY==dropy){ 
        pick3 = false;
        

        score+=10;
        dropcount++;
        OnePersonCar=false;

   randomno(dropx,dropy);
   randomno(rx3,ry3);
    }
}

}
 glutPostRedisplay();
   }

void Timer(int unused) {

//    Move the demo car back and forth automatically/// 

    demospeed++;                            //variable that increase

    if(demospeed>=8 && dropcount<=9){        ///logic is that the game run 10 time per second so we
    movedemocar();                             //  move car initially when game run 8 time
if(dropcount<5){demospeed=0;}                 // and changing demo speed to change speed as drop increases
else if(dropcount<7){demospeed=3;}
else if(dropcount<=9){demospeed=6;}



}



if (dropcount>9){
 movedemocar();}


   if(game){                                           /// game 10 times per second so 
  counttime++;                                       //  we increment a varible when it reach to 10
  if(counttime==10){counttime=0;timeleft--;}         // we simple decrement the time left by 1 and set variable to 0
  if(timeleft<=0){gameend=true;}                   // when time left is ==0 then game over
    if(score>=100){gameend=true;}               /// to increase cpp calculation i use the score condition on winning game here
    else if(score<-50){gameend=true;}

   }

 

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick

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
    LoadHighScores();                              // load the saved top five players
    FreeImage_Initialise();
    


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
    // glutMouseFunc(MouseClicked);            // mouse button clicks
    // glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    // glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)



    system("pkill mpg123; mpg123 -q -l 0 song.mp3 &");
glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_CONTINUE_EXECUTION);
glutCloseFunc([]{ system("pkill mpg123"); });
glutMainLoop();
system("pkill mpg123");
FreeImage_DeInitialise();

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    

    return 0;
}
void randomno(int &x ,int &y){

     do{
      x= rand()% 20;
       y= rand()% 20;
                          }while(arr[x][y]==1 || arr[x][y]==2||
    arr[x][y]==3 ||     arr[x][y]==4   ||   arr[x][y]==5||
arr[x][y]==6||arr[x][y]==7 ||arr[x][y]==8 ||arr[x][y]==9  );

  }






//===================================================================================================================================
//==============================================================================================================================================
// NOTES AND ROUGH WORK dec 2026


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

///  16 dec 2026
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
//   chart at side fuel,person pick waiting,score and time,image render, file name entry ,yelllow car points
//  speed logic,person increase
// 20 dec 2026


//  file handling .. 20 minites
// yellow car score add ..20 minits
///    image render if it can ..1 hour 
//  set the grid so it has must at least the minimum requirnment 2 hous

// 23 dec 2026                                                              


//26 dec
// random map variable m
//passenger one more 
// start random colour and there should be an intro     done
//   last comment and correct name s for the display game variable

// game is completed now
//##################################################################################
// #################################################################################
// NAME : MUHAMMAD TOQEER AKBAR
// REG NO: 260201031
// CLASS: CS-07-B

// SMESTER PROJECT 2026 OF PF SUBMMITED TO "SIR MUHAMMAD USMAN KHAN"
//###################################################################################
//###################################################################################
// ============================================================