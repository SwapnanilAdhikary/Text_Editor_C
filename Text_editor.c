#include<stdio.h>
#include<termios.h>
#include<unistd.h>
#include <stdlib.h>
#include<ctype.h>
#include<errno.h>
#include<sys/ioctl.h>

struct editorConfig {
    int screenrows;
    int screencols;
    struct termios orig_termios;
  };
  struct editorConfig E;
// define a macro to get the control key
#define CTRL_KEY(k) ((k) & 0x1f)


void die(const char *s){
    write(STDOUT_FILENO, "\x1b[2J", 4);
    write(STDOUT_FILENO, "\x1b[H", 3);

    perror(s);
    exit(1);
}
void disable_raw_mode(){
    if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&E.orig_termios) == -1){
        die("tcsetattr");
    }
}
void enable_raw_mode(){
    if(tcgetattr(STDIN_FILENO,&E.orig_termios) == -1){
        die("tcgetattr");
    }
    atexit(disable_raw_mode);

    struct termios raw = E.orig_termios;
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

char editor_read_key(){
    int nread;
    char c;
    while((nread = read(STDIN_FILENO,&c,1)) != 1){
        if(nread == -1 && errno != EAGAIN){ 
            die("read");
        }
    }
    return c;
}

void editorProcessKeypress(){
    char c = editor_read_key();
    switch(c){
        case CTRL_KEY('q'):
            write(STDOUT_FILENO, "\x1b[2J", 4);
            write(STDOUT_FILENO, "\x1b[H", 3);
            exit(0);
            break;
    }
}

void editorDrawRows(){
    int y;
    for(y = 0; y< E.screenrows;y++){
        write(STDOUT_FILENO, "~\r\n", 3);
    }
}
void editorRefreshScreen(){
    write(STDOUT_FILENO,"\x1b[2J",4);
    write(STDOUT_FILENO, "\x1b[H", 3);
    editorDrawRows();
    write(STDOUT_FILENO, "\x1b[H", 3);
   
}

int getWindowSize(int *rows, int *cols){
    struct winsize ws;
    if(ioctl(STDOUT_FILENO,TIOCGWINSZ,&ws) == -1 || ws.ws_col == 0){
        return -1;
    }else{
        *cols = ws.ws_col;
        *rows = ws.ws_row;
        return 0;
    }
}

void initEditor(){
    if(getWindowSize(&E.screenrows,&E.screencols) == -1){
        die("getWindowSize");
    }
}


int main(){
    enable_raw_mode();
    initEditor();
    while(1){
        editorRefreshScreen();
        editorProcessKeypress();
    }
    disable_raw_mode();
    return 0;
}