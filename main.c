#include <stdio.h>
#include <string.h>
#include <windows.h>

char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char *morse[26] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.",
    "--.", "....", "..", ".---", "-.-", ".-..",
    "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-",
    "-.--", "--.."
};

int mn[26] = {2,4,4,3,1,4,3,4,2,4,3,4,2,2,3,4,4,3,3,1,3,4,3,4,4,4};

void delete(char B[], int start, int end){
    int i = 0;
    while(B[end+1+i] != '\0'){
        B[start+i] = B[end+1+i];
        i++;
    }
    B[start+i] = '\0';
}

int main(){

    int Start = 1;
    char input[200] = "", Res[200] = "", saver[200] = "";
    int enter = 0;
    int t = 0;

    while(Start == 1){
        printf("\033[2J\033[H");
        if(enter == 0){
        printf("Enter 'Stop' to exit the program.\n");
        printf("Enter 'Clear' to clear the result.\n");
        printf("Enter 'Change' to change the input mode.\n");
        printf("you can type morsecode into alphabet or type alphabet into morsecode.\n");
        }else{
            printf("Pressed 'backspace' to exit the program.\n");
            printf("Pressed 'spacebar and enter' to enter morse code.\n");
            printf("if you press spacebar less than 250ms, it will be '.'\n");
            printf("if you press spacebar between 250ms and 500ms, it will be '-'\n");
            printf("if you press spacebar more than 500ms, it will be ' '\n");
            printf("Pressed 'Shift' to clear the result.\n");
            printf("Pressed 'control' to change the input mode.\n");
        }
        printf("A: .- B: -... C: -.-. \nD: -.. E: . F: ..-. \nG: --. H: .... I: .. \nJ: .--- K: -.- L: .-..\n");
        printf("M: -- N: -. O: --- \nP: .--. Q: --.- R: .-. \nS: ... T: - U: ..- \nV: ...- W: .-- X: -..- \n");
        printf("Y: -.-- Z: --..\n");
        printf("Current mode = %s \n",enter == 0 ? "type" : "spacebar");

        printf("Result = %s \n", Res);
        printf("previous command = %s \n", saver);
        printf("Input = ");
        if(enter == 0){
            fgets(input, sizeof(input), stdin);
        }
        strcpy(saver, input);
        if(enter == 1){
            input[0] = '\0';
            t = 0;
            while(GetAsyncKeyState(VK_RETURN) & 0x8000){
                Sleep(5);
            }
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

            while(enter == 1){

                // 1) space ถูกกดอยู่ และเพิ่งเริ่มกด -> จำเวลาเริ่ม
                if((GetAsyncKeyState(VK_SPACE) & 0x8000) && t == 0){
                    t = GetTickCount();
                }

                // 2) space ไม่ได้กดแล้ว แต่ t > 0 แปลว่าเพิ่งปล่อย -> ใส่ . หรือ -
                if(!(GetAsyncKeyState(VK_SPACE) & 0x8000) && t > 0){
                    int len = strlen(input);

                    if(GetTickCount() - t < 250 && GetTickCount() - t > 0){
                        input[len] = '.';
                    }
                    if(GetTickCount() - t >= 250 && GetTickCount() - t < 500){
                        input[len] = '-';
                    }
                    if(GetTickCount() - t >= 500){
                        input[len] = ' ';
                    }

                    input[len+1] = '\0';
                    t = 0;
                }
                // 3) Backspace -> กลับโหมด type
                if(GetAsyncKeyState(VK_BACK) & 0x8000){
                    Start = 0;
                    break;
                }
                if(GetAsyncKeyState(VK_SHIFT) & 0x8000){
                    Res[0] = '\0';
                    saver[0] = '\0';
                    break;
                }
                if(GetAsyncKeyState(VK_CONTROL) & 0x8000){
                    enter = 0;
                    break;
                }

                // 4) Enter -> จบการป้อน
                if(GetAsyncKeyState(VK_RETURN) & 0x8000){
                    break;
                }

                Sleep(5);
            }
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
        }

        for(int i = 0; input[i] != '\0'; i++){
            if(input[i] == '\n'){
                input[i] = '\0';
                break;
            }
        }

        if(strcmp(input, "Stop") == 0){
            Start = 0;
            continue;
        }
        if(strcmp(input, "Clear") == 0){
            Res[0] = '\0';
            saver[0] = '\0';
            continue;
        }
        if(strcmp(input, "Change") == 0){
            enter = 1;
            continue;
        }

        int n = 0;
        while(input[0] != '\0'){
            if (input[0] == '.' || input[0] == '-'){
                while(input[n] != ' ' && input[n] != '\0'){
                    n++;
                }

                int i;
                for(i = 0; i < 26; i++){
                    if(n == mn[i] && strncmp(input, morse[i], n) == 0){

                        int len = strlen(Res);
                        if(len < 199){
                            Res[len] = alphabet[i];
                            Res[len+1] = '\0';
                        }

                        delete(input, 0, n-1);
                        break;
                    }
                }
                if(i == 26){
                    break;
                }
                n = 0;
                while(input[0] == ' '){
                    delete(input, 0, 0);
                }
            }else{
                int i;
                char c = input[0];
                if(c >= 'a' && c <= 'z'){
                    c = c-'a'+'A';
                }

                for(i = 0; i < 26; i++){
                    if(c == alphabet[i]){   
                        strcat(Res, morse[i]);
                        strcat(Res, " ");
                        break;
                    }
                }
                delete(input, 0, 0);
            }
            
        }
    }

    return 0;
}