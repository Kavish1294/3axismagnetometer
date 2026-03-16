/*
GUI for reading field flux gate(A magnetometer from Bartington, Model:Mag-03DAM) using Ncurses
Author: Latiful Kabir
Date: 1/2/15
  
*/


#include<stdlib.h>
#include<ctype.h>
//#include<curses.h>
#include<math.h>
#include<unistd.h>
#include<stdio.h>
#include<string>
#include<time.h>
#include<iomanip>
#include"FluxGate.h"
#include"n3HeMag.h"
#include"Constants.h"
#include <iostream>
#include <fstream>
#include <vector>


char* CurrentTime(char *strname,int strlen);
extern char response;
extern int sleep_time;
extern bool stop;

int main(int argc, char* argv[]) 
{
  printf("argv = %s\n",argv[1]); 
  char* filename = argv[1];
  printf("filename = %s\n",filename);
  
  //WINDOW * mainwin;
    int value;

    int strlen=100;
    char *strname= new char[strlen];
    int loop=0;

    //These are from Tennessee's offset weirdness:
    //float xOff = 4.22;
    //float yOff = 1.27;
    //float zOff = 2.749;

    //And they commented this out for some reason that I'm not worried about.
    /*  Initialize ncurses  */

    /*
    if ( (mainwin = initscr()) == NULL ) 
    {
	fprintf(stderr, "Error initializing ncurses.\n");
	exit(EXIT_FAILURE);
    }

    noecho();                  /*  Turn off key echoing                 */
    //keypad(mainwin, TRUE);     /*  Enable the keypad for non-char keys  */
    /*

    mvprintw(3, 30, "Welcome to n3He Flux Gate GUI Program ");
    mvprintw(4, 30,"Please wait while Flux Gate is initialized ... ...");
    refresh();
    */
//---------------------------------------------------------
    bool signon=false;
    bool continuous=true;
    double field[8];

    SignOn(signon);
    if(signon)
    {
	FluxGate p(PORT,BAUD);
	if(p.CheckStatus()!=1);
	{

//------------------Null Scan------------------------
	    usleep(2000000);
	    p.Write("\1"); //Polled mode command token
	    usleep(sleep_time);
	    p.Write("\000"); //Channele 0 * 16 in Octal
	    usleep(sleep_time);
	    p.Write("\1"); //Checksum value
	    usleep(2*sleep_time);
	    p.Write("\201");
	    usleep(sleep_time);
	    p.Write("\17"); //Placeholder
	    usleep(sleep_time);
	    p.Write("\220"); //Checksum Value
	    usleep(2*sleep_time);
	    response=p.Read();

	    std::vector<float> BVals;
	    std::vector<std::vector<float> > measuredVals;
//-----------------------------------------------------	
	    std::cout << "Welcome to n3He Flux Gate GUI Program" << '\n';
	    float zVal = 0.0f;
	    while(continuous && !stop)
	    {
	      std::cout << "Input Z value: ";
	      std::cin >> zVal;
	      std::cin.clear();
	      std::cout << "this is the zVal: " << zVal << '\n';
	      BVals.clear();
	      ReadField(p,field);
	      
	      double Bmag = field[0]*field[0]+field[1]*field[1]+field[2]*field[2];
	      Bmag = sqrt(Bmag);

//-------------------------Parameters List------------------------------
	      std::cout << "FIELD MAG: " << Bmag << " Gauss" << '\n';
	      std::cout <<  "Field X1: " << field[0] << " Gauss" << '\n';
		std::cout <<  "Field Y1: " << field[1] << " Gauss" << '\n';
		std::cout <<  "Field Z1: " << field[2] << " Gauss" << '\n';
		std::cout <<  "Max Range: " << field[6] << " Gauss" << '\n';
		std::cout <<  "Offset: " << field[7] << " Gauss" << '\n';

		// sleep(1);
		BVals.push_back(field[0]);
		  BVals.push_back(field[1]);
		  BVals.push_back(field[2]);
		  measuredVals.push_back(BVals);
		  std::cout <<  "Num Points: " << measuredVals.size() << '\n';
		  std::ofstream myfile;
		  myfile.open(filename, std::ios_base::app);
		  myfile << zVal << ' ' << field[0] << ' ' << field[1] << ' ' << field[2] << '\n';
		  myfile.close();
		  //myfile.open("test2.csv", std::ios_base::app);
		  //myfile << zVal-xOff << ' ' << field[0] << ' ' << zVal-yOff << ' ' << field[1] << ' ' << zVal-zOff <<  ' ' << field[2] << '\n';
		  //myfile.close();
	    }
   
	}
    }
    delete[] strname;
    return EXIT_SUCCESS;
}


/*  Struct to hold keycode/keyname information  */



/*  Returns a string describing a character passed to it  */


char* CurrentTime(char *strname,int strlen)
{
	time_t time_now;
	time(&time_now);
	struct tm my_time;
	localtime_r (&time_now,&my_time);
	snprintf(strname,strlen,"%04d-%02d-%02d-%02d-%02d-%02d",my_time.tm_year+1900,my_time.tm_mon+1,my_time.tm_mday,my_time.tm_hour,my_time.tm_min,my_time.tm_sec);
        return strname;
}



