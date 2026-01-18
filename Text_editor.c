#include<stdio.h>
#include<termios.h>
#include<unistd.h>
#include <stdlib.h>
#include<ctype.h>
#include<errno.h>


struct termios orig_termios;


void die(const char *s){
    perror(s);
    exit(1);
}



void disable_raw_mode(){
    tcsetattr(STDIN_FILENO,TCSAFLUSH,&orig_termios);
}

void enable_raw_mode(){
    if(tcgetattr(STDIN_FILENO,&orig_termios) == -1){
        die("tcgetattr");
    }
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_lflag &= ~(ECHO | ICANON | ISIG);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 10;

    if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&raw) == -1){
        die("tcsetattr");
    }
}


int main(){
    enable_raw_mode();
    char c;
    while(read(STDIN_FILENO,&c,1) == 1 && c != 'q')
    {
        if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) die("read");
        if(c == '\t') // if a tab is detected, print \t
        {
            write(STDOUT_FILENO,"\\t",2);
        }
        else if(c == '\n') // if a new line is detected, print \n
        {
            write(STDOUT_FILENO,"\\n",2);
        }
        else{ // if any other character is detected, print the character
            write(STDOUT_FILENO,&c,1);
        }
        if(iscntrl(c)){ // if the character is a control character, print the ASCII value
            printf("%d\r\n",c);
        }else{ // if the character is not a control character, print the ASCII value and the character
            printf("%d ('%c')\r\n",c,c);
        }
    }
    return 0;
}