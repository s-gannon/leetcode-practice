#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#define sizearr(a) sizeof(a)/sizeof(a[0])
#define mask(a) 31 & a
#define lower(a) a + 32
#define upper(a) a - 32

int numberOfSpecialChars(char * word){
    int num_special = 0;
    bool * special_chars = calloc(26, sizeof(bool));

    int i = 0;

    if(word[1] == 0){
        return 0;
    }

    while(word[i] != 0){
        int j = i + 1;
        if(special_chars[mask(word[i])]){
            i++;
            continue;
        }
        while(word[j] != 0){
            if(islower(word[i])){
                if(!(lower(word[j]) - word[i])){
                    special_chars[mask(word[i])] = true;
                }
            }
            if(isupper(word[i])){
                if(!(upper(word[j]) - word[i])){
                    special_chars[mask(word[i])] = true;
                }
            }
            j++;
        }
        i++;
    }

    for(int i = 0; i < 26; i++){
        if(special_chars[i])
            num_special++;
    }

    return num_special;
}

int main(void){
    printf("%d\n", numberOfSpecialChars("ZY"));
    return 0;
}
