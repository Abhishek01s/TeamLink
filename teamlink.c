#include <locale.h>
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <direct.h>
#define mkdir _mkdir
#include <windows.h>
#else
#include <sys/stat.h>
#include <dirent.h>
#endif

char *choices[] = {
    " █▀▀ █▀▄ █▀▀ █▀█ ▀█▀ █▀▀ ",
    " █   █▀▄ █▀▀ █▀█  █  █▀▀ ",
    " ▀▀▀ ▀ ▀ ▀▀▀ ▀ ▀  ▀  ▀▀▀ ",
    " █▀▄ █▀▀ █▀█ █▀▄ ", 
    " █▀▄ █▀▀ █▀█ █ █ ",
    " ▀ ▀ ▀▀▀ ▀ ▀ ▀▀  ",
    " █ █ █▀█ █▀▄ █▀█ ▀█▀ █▀▀ ", 
    " █ █ █▀▀ █ █ █▀█  █  █▀▀ ", 
    " ▀▀▀ ▀   ▀▀  ▀ ▀  ▀  ▀▀▀ ",
    " █▀▄ █▀▀ █   █▀▀ ▀█▀ █▀▀ ", 
    " █ █ █▀▀ █   █▀▀  █  █▀▀ ",
    " ▀▀  ▀▀▀ ▀▀▀ ▀▀▀  ▀  ▀▀▀ ",
    " █▀▀ █ █ ▀█▀ ▀█▀ ", 
    " █▀▀ ▄▀▄  █   █  ", 
    " ▀▀▀ ▀ ▀ ▀▀▀  ▀  ",
};
int n_choices = sizeof(choices) / sizeof(char *);
int choice = 0;
int selected = 2;
int c;

char fields[5][2][33];
char no_fields;

char srch[33];

void mread(WINDOW *win);

void searchM(WINDOW *win){
    srch[0]='\0';
    mvwprintw(win, 15, 0, "Search: ");
    wgetstr(win, srch);
    wclear(win);
    wrefresh(win);
    mread(win);
}

void readConfig(){
    FILE *fp = fopen("config.txt", "r");
    char n;
    for(char i=0; i<2; i++){
        for(char j=0; j<2; j++){
            fgets(fields[i][j], 33, fp);
            char len = strlen(fields[i][j]);
            if (len==32){
                if((n=fgetc(fp))!='\n'){
                    ungetc(n, fp);
                }
                else{
                    fields[i][j][len-1]='\0';
                }
            }
            else{
                fields[i][j][len-1]='\0';
            }
        }
    }
    no_fields = fgetc(fp)-'0'+2;
    fgetc(fp); // skip extra \n
    for(char i=0; i<no_fields-2; i++){
        for(char j=0; j<2; j++){
            fgets(fields[2+i][j], 33, fp);
            char len = strlen(fields[2+i][j]);
            if (len==32){
                if((n=fgetc(fp))!='\n'){
                    ungetc(n, fp);
                }
                else{
                    fields[2+i][j][len-1]='\0';
                }
            }
            else{
                fields[2+i][j][len-1]='\0';
            }
        }
    }
    fclose(fp);
}

void setup(FILE *fp){
    move(10, 0);
    char bff[33];
    printw("Looks like its your first time using TEAMLINK\n"
           "Please fill the details below so we can set things for you\n\n"
           "What should we call the field that will hold UNIQUE ID [Max 32]: ");
    refresh();
    getstr(bff);
    fprintf(fp, "%s\n", bff);
    printw("How many characters long can %s be [Max 32]: ", bff);
    refresh();
    getstr(bff);
    fprintf(fp, "%s\n", bff);
    printw("What should we call the field that will hold ENTITY NAME [Max 32]: ");
    refresh();
    getstr(bff);
    fprintf(fp, "%s\n", bff);
    printw("How many characters long can %s be [Max 32]: ", bff);
    refresh();
    getstr(bff);
    fprintf(fp, "%s\n", bff);
    while (1){
        mvprintw(17, 0, "How many Additional fields are required (Excluding ID & NAME) [Max 3]: ");
        refresh();
        bff[0] = getch();
        if(bff[0]-'0'>3 || bff[0]-'0'<0){
            move(17, 0);
            clrtoeol();
            mvprintw(18, 0, "Invalid Response");
            continue;
        }
        break;
    }
    fprintf(fp, "%c\n", bff[0]);
    char no_addFields = bff[0]-'0';
    for(char i=0; i<no_addFields; i++){
        mvprintw(18+2*i, 0, "Enter Title of Field %d [Max 32]: ", i+1);
        refresh();
        getstr(bff);
        fprintf(fp, "%s\n", bff);
        mvprintw(19+2*i, 0, "Enter Char Limit for Field %s [Max 32]: ", bff);
        refresh();
        getstr(bff);
        fprintf(fp, "%s\n", bff);
    }
    move(6, 0);
    clrtobot();
    refresh();
}

void mread(WINDOW *win) {
    noecho();
    char path[atoi(fields[0][1]) + 10];
    char bff[33];
    short i = 0;
    char x = 0;
    struct dirent *entry;
    
    #ifdef _WIN32
    WIN32_FIND_DATA findFileData;
    HANDLE hFind = FindFirstFile("./Data/*", &findFileData);
    if (hFind == INVALID_HANDLE_VALUE) {
        perror("FindFirstFile");
        return;
    }
    #else
    DIR *dp = opendir("./Data");
    if (dp == NULL) {
        perror("opendir");
        return;
    }
    #endif
    
    for (char j = 0; j < no_fields; j++) {
        if (j == 0) {
            mvwprintw(win, 0, 0, fields[0][0]);
        } else {
            x += atoi(fields[j - 1][1]) > strlen(fields[j - 1][0]) ? atoi(fields[j - 1][1]) + 1 : strlen(fields[j - 1][0]) + 1;
            mvwprintw(win, 0, x, fields[j][0]);
        }
    }

    #ifdef _WIN32
    do {
        if (strcmp(findFileData.cFileName, ".") == 0 || strcmp(findFileData.cFileName, "..") == 0) continue;
        snprintf(path, sizeof(path), "Data/%s", findFileData.cFileName);
    #else
    while ((i != 12) && (entry = readdir(dp)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        snprintf(path, sizeof(path), "Data/%s", entry->d_name);
    #endif
        FILE *fp = fopen(path, "r");
        if (fp == NULL) continue;
        
        memcpy(bff, entry->d_name, strlen(entry->d_name) - 4);
        bff[strlen(entry->d_name) - 4] = '\0';
        short x = 0;
        char idBff[33];
        memcpy(idBff, bff, sizeof(bff));
        
        for (char j = 0; j < no_fields - 1; j++) {
            for (char n = 0, c; (c = fgetc(fp)) != EOF; n++) {
                if (c == '\n') {
                    bff[n] = '\0';
                    break;
                }
                bff[n] = c;
            }
            if (strlen(srch) != 0) {
                if (j == 0 && strstr(bff, srch) == NULL) {
                    break;
                }
            }
            if (j == 0) {
                ++i;
                mvwprintw(win, i, x, idBff);
            }
            x += atoi(fields[j][1]) > strlen(fields[j][0]) ? atoi(fields[j][1]) + 1 : strlen(fields[j][0]) + 1;
            mvwprintw(win, i, x, bff);
        }
        fclose(fp);
    #ifdef _WIN32
    } while (FindNextFile(hFind, &findFileData) != 0);
    FindClose(hFind);
    #else
    }
    closedir(dp);
    #endif

    wrefresh(win);
    while (1) {
        int c = wgetch(win);
        switch (c) {
            case 's': // search mode
                wmove(win, 0, 0);
                echo();
                searchM(win);
                break;
            case 27: // Esc
                break;
        }
        if (c == 27 || c == 's') {
            echo();
            break;
        }
    }
}


void update(WINDOW *win){
    char path[atoi(fields[0][1])+10];
    while (1) {
        strcpy(path, "Data/");
        mvwprintw(win, 0, 0, "Enter %s: ", fields[0][0]);
        wrefresh(win);
        wscanw(win, "%s", &path[5]);
        strcat(path, ".txt");
        FILE *fp = fopen(path, "r");
        if (fp == NULL){
            wmove(win, 0, 0);
            wclrtoeol(win);
            mvwprintw(win, 1, 0, "This %s does not exist", fields[0][0]);
            continue;
        }
        wmove(win, 1, 0);
        wprintw(win, "Press ");
        for(char i=1; i<no_fields; i++){
            wprintw(win, "%d for %s; ", i, fields[i][0]);
        }
        wrefresh(win);
        noecho();
        char n;
        while (1){
            n = wgetch(win) - '0';
            if(n>no_fields-1 || n<1){
                wmove(win, 2, 0);
                wprintw(win, "Invalid Response");
                wrefresh(win);
                continue;
            }
            break;
        }
        wmove(win,1,0);
        wclrtobot(win);
        wprintw(win, "Enter New %s: ", fields[n][0]);
        wrefresh(win);
        char bff[atoi(fields[n][1])+1];
        char fbff[32*no_fields+no_fields+1];
        echo();
        wgetstr(win, bff);
        short z=0;
        for(char i=0; i<n-1; i++){
            char m;
            while((m=fgetc(fp))!='\n'){
                fbff[z]=m;
                z++;
            }
            fbff[z]='\n';
            z++;
        }
        if(z!=0){
            fbff[z]='\0';
            strcat(fbff, bff);
            z=strlen(fbff);
            fbff[z]='\n';
            z++;
        }
        else{
            strcpy(fbff, bff);
            z=strlen(fbff);
            fbff[z]='\n';
            z++;
        }
        while((fgetc(fp))!='\n');
        for(char i=0; i<no_fields-n-1; i++){
            char m;
            while((m=fgetc(fp))!='\n'){
                fbff[z]=m;
                z++;
            }
            fbff[z]='\n';
            z++;
        }
        fbff[z]='\0';
        fclose(fp);
        fp=fopen(path, "w");
        fprintf(fp, "%s", fbff);
        wprintw(win, "Success, continue? (y/n): ");
        while (1) {
            path[0] = wgetch(win);
            if(path[0]=='y'||path[0]=='n'){
                break;
            }
            wmove(win, 1, 0);
            wclrtoeol(win);
            mvwprintw(win, 1, 0, "Not a valid choice (y/n) only");
            wrefresh(win);
        }
        if(path[0]=='n'){
            wclear(win);
            wrefresh(win);
            fclose(fp);
            break;
        }
        wclear(win);
        wrefresh(win);
        fclose(fp);
    }
}

void delete(WINDOW *win){
    char path[25];
    while (1) {
        strcpy(path, "Data/");
        mvwprintw(win, 0, 0, "Enter %s: ", fields[0][0]);
        wrefresh(win);
        wscanw(win, "%s", &path[5]);
        strcat(path, ".txt");
        if (remove(path)){
            wmove(win, 0, 0);
            wclrtoeol(win);
            mvwprintw(win, 1, 0, "%s does not exist", fields[0][0]);
            continue;
        }
        wmove(win, 1, 0);
        wclrtoeol(win);
        wprintw(win, "Success, continue? (y/n): ");
        wrefresh(win);
        while (1) {
            path[0] = wgetch(win);
            if(path[0]=='y'||path[0]=='n'){
                break;
            }
            wmove(win, 1, 0);
            wclrtoeol(win);
            mvwprintw(win, 1, 0, "Not a valid choice (y/n) only");
            wrefresh(win);
        }
        if(path[0]=='n'){
            wclear(win);
            wrefresh(win);
            break;
        }
        wclear(win);
        wrefresh(win);
    }
}

void create(WINDOW *win){
    char bff[33];
    char path[25];
    while (1) {
        while (1){
            mvwprintw(win, 0, 0, "Enter %s: ", fields[0][0]);
            wrefresh(win);
            wgetstr(win, bff);
            strcpy(path, "Data/");
            strcat(path, bff);
            strcat(path, ".txt");
            FILE *fp = fopen(path, "wx");
            if(fp==NULL){
                wmove(win, 0, 0);
                wclrtoeol(win);
                mvwprintw(win, 1, 0, "%s already Exists", fields[0][0]);
                continue;
            }
            wmove(win, 1, 0);
            wclrtoeol(win);
            for(char i=1; i<no_fields; i++){
                wprintw(win, "Enter %s: ", fields[i][0]);
                wrefresh(win);
                wgetstr(win, bff);
                fprintf(fp, "%s\n", bff);
            }
            fclose(fp);
            break;
        }
        wprintw(win, "Success, continue? (y/n): ");
        wrefresh(win);
        while (1) {
            bff[0] = wgetch(win);
            if(bff[0]=='y'||bff[0]=='n'){
                break;
            }
            wmove(win, no_fields+3, 0);
            wclrtoeol(win);
            wprintw(win, "Not a valid choice (y/n) only");
            wrefresh(win);
        }
        if(bff[0]=='n'){
            wclear(win);
            wrefresh(win);
            break;
        }
        wclear(win);
        wrefresh(win);
    }
}

void pr_men(WINDOW *win, int selected){ 
    int x = 1;
    int y = 1;
    for (short i = 0; i < n_choices; ++i) {
        if ((selected-1)/3 == i/3) {
            wattron(win, A_REVERSE);
            mvwprintw(win, y, x, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        } else
            mvwprintw(win, y, x, "%s", choices[i]);
        ++y;
    }
    wrefresh(win);

}

int main(){
    mkdir("Data", 0755);
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    curs_set(0);
    printw(
    "████████╗███████╗ █████╗ ███╗   ███╗██╗     ██╗███╗   ██╗██╗  ██╗\n"
    "╚══██╔══╝██╔════╝██╔══██╗████╗ ████║██║     ██║████╗  ██║██║ ██╔╝\n"
    "   ██║   █████╗  ███████║██╔████╔██║██║     ██║██╔██╗ ██║█████╔╝\n" 
    "   ██║   ██╔══╝  ██╔══██║██║╚██╔╝██║██║     ██║██║╚██╗██║██╔═██╗\n" 
    "   ██║   ███████╗██║  ██║██║ ╚═╝ ██║███████╗██║██║ ╚████║██║  ██╗\n"
    "   ╚═╝   ╚══════╝╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝╚═╝╚═╝  ╚═══╝╚═╝  ╚═╝"
    );
    refresh();
    FILE *fp = fopen("config.txt", "wx");
    if (fp!=NULL){
        setup(fp);
        fclose(fp);
    }
    readConfig();
    WINDOW *win = newwin(25, 70, (LINES-25)/2, (COLS-70)/2);
    keypad(win, TRUE);
    box(win, 0, 0);
    pr_men(win, selected);
    while (1) {
        c = wgetch(win);
        switch (c) {
            case KEY_UP:
                if (selected == 2)
                    selected = n_choices-1;
                else
                    selected-=3;
                break;
            case KEY_DOWN:
                if (selected == n_choices-1)
                    selected = 2;
                else 
                    selected+=3;
                break;
            case 10:
                choice = selected;
        }
        pr_men(win, selected);
        if (choice != 0) {
            if (choice == n_choices-1){
                break;
            }
            switch (choice){
                case 2:
                    wclear(win);
                    wrefresh(win);
                    create(win);
                    break;
                case 5:
                    wclear(win);
                    wrefresh(win);
                    mread(win);
                    wclear(win);
                    srch[0]='\0';
                    break;
                case 8:
                    wclear(win);
                    wrefresh(win);
                    update(win);
                    break;
                case 11:
                    wclear(win);
                    wrefresh(win);
                    delete(win);
                    break;
            }
            choice = 0;
            c = 0;
            box(win, 0, 0);
            pr_men(win, selected);
        }
    }
    endwin();
    return 0;
}