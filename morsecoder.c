#include<stdio.h>
#include<string.h>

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
    char input[200], Res[200] = "", saver[200] = "";

    while(Start == 1){
        printf("\033[2J\033[H");
        printf("A: .- B: -... C: -.-. \nD: -.. E: . F: ..-. \nG: --. H: .... I: .. \nJ: .--- K: -.- L: .-..\n");
        printf("M: -- N: -. O: --- \nP: .--. Q: --.- R: .-. \nS: ... T: - U: ..- \nV: ...- W: .-- X: -..- \n");
        printf("Y: -.-- Z: --..\n");

        printf("Result = %s \n", Res);
        printf("previous command = %s \n", saver);
        printf("Input = ");

        fgets(input, sizeof(input), stdin);
        strcpy(saver, input);

        input[strcspn(input, "\n")] = '\0';

        if(strcmp(input, "Stop") == 0){
            Start = 0;
            continue;
        }

        if(strcmp(input, "Clear") == 0){
            Res[0] = '\0';
            saver[0] = '\0';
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
                char x = input[0];
                if (x >= 'a' && x <= 'z'){
                    input[0] = x - 'a' + 'A';
                }
                for(i = 0; i < 26; i++){
                    if(input[0] == alphabet[i]){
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
