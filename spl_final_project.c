#include<stdio.h>
#include<string.h>
#include<stdbool.h>

#define FAIL_VAL -99999
#define SUCCESS_VAL 99999
#define MAX_USER 20
#define MAX_LEN 200

char emailArr[MAX_USER][MAX_LEN];
char passArr[MAX_USER][MAX_LEN];
char nameArr[MAX_USER][MAX_LEN];
char addressArr[MAX_USER][MAX_LEN];
int user_count = 0;

bool ischar(char c) {
    return ((c >= 'a' && c <= 'z'));
}

bool is_uppercase(char c) {
    return ((c >= 'A' && c <= 'Z'));
}

bool isvalidemail(char *s) {
    int pt = -1, at = -1, atcount = 0;
    if (!ischar(s[0])) {
        return 0;
    }
    for (int i = 0; i < strlen(s); i++) {
        if (s[i] == '@') {
            at = i;
            atcount++;
        }
        if (s[i] == '.') {
            pt = i;
        }
        if (is_uppercase(s[i])) {
            printf("\n\n\t All characters of your mail must be lowercase :) ");
            return 0;
        }
    }
    if (at > pt || at == -1 || pt == -1 || atcount > 1) {
        printf("\n\n\t Your mail must have contained one '@' and a dot '.' ");
        printf("\n\n\t You have to write '@' sign before dot '.' sign.");
        printf("\n\t Avoid '@' twice in your mail.");
        printf("\n\t Avoid '.' sign as the last character of your mail.");
        return 0;
    }
    if (s[pt] == s[strlen(s) - 1]) {
        printf("\n\n\t You can't write '.' sign as the last character of your mail.");
        return 0;
    }
    return 1;
}

bool isspecialchar(char c) {
    return ((c == '$' || c == '@' || c == '*' || c == '#'));
}

bool isuppercase(char c) {
    return ((c >= 'A' && c <= 'Z'));
}

bool islowercase(char c) {
    return ((c >= 'a' && c <= 'z'));
}

bool isdigit(char c) {
    return ((c >= 48 && c <= 57));
}

bool ispassword(char *s) {
    int digit = 0, upc = 0, lwc = 0, spc = 0;
    if (strlen(s) < 8) {
        printf("\n\n\t Password should contain at least 8 characters. ");
        return 0;
    }
    for (int i = 0; i < strlen(s); i++) {
        if (isuppercase(s[i])) {
            upc++;
            continue;
        }
        if (islowercase(s[i])) {
            lwc++;
            continue;
        }
        if (isdigit(s[i])) {
            digit++;
            continue;
        }
        if (isspecialchar(s[i])) {
            spc++;
            continue;
        }
    }
    if (lwc == 0 || upc == 0 || spc == 0 || digit == 0) {
        return 0;
    }
    return 1;
}

bool iscopymail(char *s) {
    for (int i = 0; i < user_count; i++) {
        if (!strcmp(s, emailArr[i])) {
            return 1;
        }
    }
    return 0;
}

int signupUser(char email[], char pass[]) {
    if (!isvalidemail(email)) {
        printf("\n\n\t INVALID EMAIL FORMAT :) ");
        printf("\n\t SIGNUP FAILED :) ");
        return FAIL_VAL;
    }
    if (iscopymail(email)) {
        printf("\n\n\t GIVEN MAIL IS ALREADY REGISTERED !!! ");
        printf("\n\n\t PLEASE TRY WITH ANOTHER MAIL :) ");
        printf("\n\n\t\t SIGNUP FAILED :) ");
        return FAIL_VAL;
    }
    if (!ispassword(pass)) {
        printf("\n\t PASSWORD IS NOT IN VALID FORMAT !!! ");
        printf("\n\n\t The password must have contained both Uppercase and Lowercase letters,");
        printf("\n\t Digits,Special characters like $ # * @ and at least 8 characters.");
        printf("\n\n\t SIGNUP FAILED :) ");
        return FAIL_VAL;
    } else {
        sprintf(emailArr[user_count], "%s", email);
        sprintf(passArr[user_count], "%s", pass);
        user_count++;
        printf("\n\n\t SIGN UP SUCCESSFUL !!! ");
    }
    return user_count;
}

int loginUser(char email[], char pass[]) {
    for (int i = 0; i < user_count; i++) {
        if (!strcmp(email, emailArr[i])) {
            if (!strcmp(pass, passArr[i])) {
                printf("\n\n\t LOGIN SUCCESSFUL !!! ");
                return i;
            }
            printf("\n\n\t INCORRECT PASSWORD :) ");
            printf("\n\t LOGIN FAILED :) ");
            return FAIL_VAL;
        }
    }
    printf("\n\n\t Email is not registered or invalid mail :) ");
    printf("\n\t LOGIN FAILED :) ");
    return FAIL_VAL;
}

int buildUserProfile(char email[], char firstName[], char lastName[], char address[]) {
    for (int i = 0; i < user_count; i++) {
        if (!strcmp(email, emailArr[i])) {
            sprintf(addressArr[i], "%s", address);
            sprintf(nameArr[i], "%s", firstName);
            for (int k = strlen(firstName), j = 0; j <= strlen(lastName); j++, k++) {
                if (j == 0) {
                    nameArr[i][k] = 32;
                    continue;
                }
                nameArr[i][k] = lastName[j - 1];
            }
            printf("\n\n\t USER PROFILE SUCCESSFULLY UPDATED !!! ");
            return 1;
        }
    }
    printf("\n\n\t Email not found :) ");
    return FAIL_VAL;
}

int searchByName(char name[]) {
    int index[MAX_USER], count = 0;
    int a, n = 0;
    for (int i = 0; i < user_count; i++) {
        a = 0;
        if (!strcmp(name, nameArr[i])) {
            count = 1;
            index[0] = i;
            break;
        }
        for (int j = 0; j < strlen(name); j++) {
            if (name[j] != nameArr[i][j]) {
                break;
            }
            a++;
        }
        if (a == strlen(name)) {
            index[n] = i;
            count++;
            n++;
        }
    }
    if (!count) {
        printf("\n\n\t NO user found with this name :) ");
        return FAIL_VAL;
    }
    printf("\n\n\t %d user found with this name :) ", count);
    for (int i = 0; i < count; i++) {
        printf("\n\t %d :", i + 1);
        printf("\n\t EMAIL :- %s", emailArr[index[i]]);
        printf("\n\t NAME :- %s", nameArr[index[i]]);
        printf("\n\t ADDRESS :- %s", addressArr[index[i]]);
        printf("\n");
    }
    return SUCCESS_VAL;
}

int searchByAddress(char address[]) {
    int index[MAX_USER], count = 0;
    int a, n = 0;
    for (int i = 0; i < user_count; i++) {
        a = 0;
        if (!strcmp(address, addressArr[i])) {
            count = 1;
            index[0] = i;
            break;
        }
        for (int j = 0; j < strlen(address); j++) {
            if (address[j] != addressArr[i][j]) {
                break;
            }
            a++;
        }
        if (a == strlen(address)) {
            index[n] = i;
            count++;
            n++;
        }
    }
    if (!count) {
        printf("\n\n\t NO user found with this Address :) ");
        return FAIL_VAL;
    }
    printf("\n\n\t %d user found with this Address :) ", count);
    for (int i = 0; i < count; i++) {
        printf("\n\t %d :", i + 1);
        printf("\n\t EMAIL :- %s", emailArr[index[i]]);
        printf("\n\t NAME :- %s ", nameArr[index[i]]);
        printf("\n\t ADDRESS :- %s", addressArr[index[i]]);
        printf("\n");
    }
    return SUCCESS_VAL;
}

int main() {
    while (1) {
        printf("*****************************************************************************************************\n");
        printf("1. Sign Up User. 2. Login User. 3. Build User Profile. 4.Search By Name. 5. Search By Address. 6.Exit \n");
        printf("Enter your choice: ");
        int choice;
        
        // Clear input buffer and validate input
        if (scanf("%d", &choice) != 1) {
            printf("\n\t Invalid input! Please enter a number between 1-6.\n");
            // Clear the invalid input from buffer
            while (getchar() != '\n');
            continue;
        }
        
        // Validate menu choice
        if (choice < 1 || choice > 6) {
            printf("\n\t Invalid choice! Please select between 1-6.\n");
            continue;
        }
        switch (choice) {
        case 1: {
            char mail[MAX_LEN], pass[MAX_LEN];
            printf("Give User Email :");
            scanf("\n%[^\n]s", mail);
            printf("Give User Password :");
            scanf("\n%[^\n]s", pass);
            signupUser(mail, pass);
            break;
        }
        case 2: {
            char mail[MAX_LEN], pass[MAX_LEN];
            printf("Give User Email :");
            scanf("\n%[^\n]s", mail);
            printf("Give User Password :");
            scanf("\n%[^\n]s", pass);
            loginUser(mail, pass);
            break;
        }
        case 3: {
            char mail[MAX_LEN], fname[MAX_LEN], lname[MAX_LEN], address[MAX_LEN];
            printf("Give User Email :");
            scanf("\n%[^\n]s", mail);
            printf("%s\n", mail);
            printf("Give First Name :");
            scanf("\n%[^\n]s", fname);
            printf("%s\n", fname);
            printf("Give Last Name :");
            scanf("\n%[^\n]s", lname);
            printf("%s\n", lname);
            printf("Give Address :");
            scanf("\n%[^\n]s", address);
            printf("%s\n", address);
            buildUserProfile(mail, fname, lname, address);
            break;
        }
        case 4: {
            char name[MAX_LEN];
            printf("Give User Name :");
            scanf("\n%[^\n]s", name);
            searchByName(name);
            break;
        }
        case 5: {
            char address[MAX_LEN];
            printf("Give User Address :");
            scanf("\n%[^\n]s", address);
            searchByAddress(address);
            break;
        }
        case 6: {
            printf("\n\t Thank you for using the system!\n");
            break;
        }
        }
        
        if (choice == 6) {
            break;
        }
        printf("\n\n");
    }
    return 0;
}

