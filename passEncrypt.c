// User/Password encryption
// Expected arguments for the program.
// <./passEncrypt> <password_file.txt> <key_file>
// If running the program without a keyfile the program will ask if user needs to generate one.
// Compile with: gcc -std=c11 passEncrypt.c -o passEncrypt


#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 32
#define IV_SIZE 16
#define SITE_SIZE 30
#define USER_SIZE 32
#define PASS_SIZE 64

// Error Handling and Missing key.
bool errorFound = false;
bool needKey = false;

// Key related variables
unsigned char masterKey[KEY_SIZE];

// Vault.txt related variables
char *vault_file_name;

// Function Prototypes
void spacer(short type);
void checkProgramInput(int argc, char *argv[]);
void byteToHex(unsigned char *bytes, int len, char *hex);
void hexToBytes(char *hex, int len, unsigned char *bytes);
void generateKey();
void generateIV(char *iv);
void fileOpenedSuccesfully(FILE * fp);
void loadKey(const char *keyfile);
void xorCrypt(unsigned char *iv_hex, unsigned char *plaintext, unsigned char *ciphertext, int size);
void printHeader(char *argv[]);
short menuSelection();
void addEntry();
void addEntryUserInput(unsigned char *site_name, char *iv, unsigned char *user, unsigned char *password);
void listSites();
short checkSitesInFile(FILE * vault);
void retrieveEntry();
short retrivalChoice(short site_num);
void deleteEntry();

int main(int argc, char *argv[])
{
    checkProgramInput(argc, argv);
    if(errorFound) return 1;
    if(needKey)
    {
        generateKey();
        return 1;
    }

    // Set global to file name
    vault_file_name = argv[1];

    printHeader(argv);
    short choice = -1;
    while(choice != 0)
    {
        choice = menuSelection();
        switch(choice)
        {
            case 0:
                // Exit Program
                printf("Goodbye!\n");
                spacer(1);
                break;
            case 1:
                // Add Entry Function
                addEntry();
                if(errorFound) return 1;
                break;
            case 2:
                // Retrieve Entry Function
                retrieveEntry();
                if(errorFound) return 1;
                break;
            case 3:
                // List Sites Function
                listSites();
                if(errorFound) return 1;
                break;
            case 4:
                // Delete Entry Function
                deleteEntry();
                if(errorFound) return 1;
                break;

        }
    }

    return 0;
}

void spacer(short type)
{
    switch(type)
    {
        case 1:
            printf("=====================================================================================\n");
            break;
        case 2:
            printf("-------------------------------------------------------------------------------------\n");
            break;
    } // End of switch
} // End of spacer()

void checkProgramInput(int argc, char *argv[])
{
    if(argc == 1)
    {
        spacer(2);
        printf("\033[0;31mNot enough arguments for program execution.\033[0m\n");
        printf("Expecting 3 arguments <program_name> <password_file.txt> <key.txt>\n");
        printf("If you dont have a key add the password file and one will be generated for you.\n");
        printf("\033[0;31mExiting the program...\033[0m\n");
        spacer(2);
        errorFound = true;
    }
    else if(argc == 2)
    {
        char answer = '?';

        spacer(2);
        printf("\033[0;31mMissing key.\033[0m\n");
        printf("Do you need to generate a key? [y/n] ");
        scanf("%c", &answer);
        spacer(2);

        // Consume newline in stdin buffer
        int c;
        while((c = getchar()) != '\n' && c != EOF);

        if(answer == 'y')
        {
            printf("A key will be generated for you.\n");
            spacer(2);
            needKey = true;
        }
        else
        {
            printf("If you have a key add it as the third argument before re-running the program.\n");
            printf("\033[0;31mExiting the program...\033[0m\n");
            spacer(2);
            errorFound = true;
        }
    }
    else if(argc == 3)
    {
        loadKey(argv[2]);
    }
    else
    {
        printf("\033[0;31mWrong amount of arguments for program execution.\033[0m\n");
        printf("Expected: <program_name> <password_file.txt> <key.txt>\n");
        printf("Exting the program...\n");
        errorFound = true;
    }

} // End of checkProgramInput()

void byteToHex(unsigned char *bytes, int len, char *hex)
{

    for (int i = 0; i < len; i++)
        sprintf(hex + (i * 2), "%02X", bytes[i]);
    hex[len * 2] = '\0';

}

void hexToBytes(char *hex, int len, unsigned char *bytes)
{
    unsigned int value;

    for(int i = 0; i < len; i++)
    {
        sscanf(hex + (i * 2), "%2X", &value);
        bytes[i] = (unsigned char)value;
    }

} // End of hexToBytes()

void generateKey()
{
    // Buffer for key.
    unsigned char buffer[KEY_SIZE];

    // For native Windows.
    #if defined(_WIN32) && !defined(__MSYS__)

        srand((unsigned int)time(NULL));

        for(int i = 0; i < KEY_SIZE; i++)
            buffer[i] = (unsigned char)(rand() % 256);
    #else // Linux, MacOS

        FILE *urandom = fopen("/dev/urandom", "rb");
        if(urandom == NULL)
        {
            printf("\033[0;31mError opening /dev/urandom.\033[0m\n");
            printf("Exiting program...\n");
            spacer(1);
            errorFound = true;
            return;
        }

        fread(buffer, 1, KEY_SIZE, urandom);
        fclose(urandom);
    #endif

    // Paste buffer string into key.txt
    FILE * fp = fopen("key.txt", "w");
    if(fp == NULL)
    {
        printf("\033[0;31mError opening key.txt\033[0m\n");
        spacer(1);
        errorFound = true;
        return;
    }

    // Turn key to hexadecimal.
    char hex[(KEY_SIZE * 2) + 1];
    byteToHex(buffer, KEY_SIZE, hex);

    // Paste key into file and close file.
    fprintf(fp, "%s\n", hex);
    fclose(fp);

    // Tell user action was successful.
    printf("\033[0;32mGenerated a key file succesully and saved as key.txt\033[0m\n");
    printf("\033[0;32mExiting the program...\033[0m\n");
    spacer(1);

} // End of generateKey()

void generateIV(char *iv)
{
    // Buffer for IV
    unsigned char buffer[IV_SIZE];

    // For native Windows
    #if defined(_WIN32) && !defined(__MSYS__)

        srand((unsigned int)time(NULL));

        for(int i = 0; i < IV_SIZE; i++)
            buffer[i] = (unsigned char)(rand() % 256);
    #else // Linux, MacOS

        FILE *urandom = fopen("/dev/urandom", "rb");
        if(urandom == NULL)
        {
            printf("\033[0;31mError opening /dev/urandom.\033[0m\n");
            printf("Exiting program...\n");
            spacer(1);
            errorFound = true;
            return;
        }

        fread(buffer, 1, IV_SIZE, urandom);
        fclose(urandom);
    #endif

    byteToHex(buffer, IV_SIZE, iv);

} // End of generateIV()

void fileOpenedSuccesfully(FILE * fp)
{
    if(fp == NULL)
    {
        printf("\033[0;31mError opening %s.\033[0m\n", vault_file_name);
        printf("Exiting Program.\n");
        errorFound = true;
        return;
    }
} // End of fileOpenedSuccesfully()

void loadKey(const char *keyfile)
{
    // Open keyfile
    FILE *fp = fopen(keyfile, "r");
    if(fp == NULL)
    {
        printf("\033[0;31mError opening key file.\033[0m\n");
        printf("Exiting Program.\n");
        errorFound = true;
        return;
    }

    // Key is stored as a hexadecimal.
    char hex[(KEY_SIZE * 2) +1];

    // Extract hexadecimal key and close key file.
    fgets(hex, sizeof(hex), fp);
    hex[strcspn(hex, "\n")] = '\0';
    fclose(fp);

    // Convert the hexadecimal key into regular bytes.
    hexToBytes(hex, KEY_SIZE, masterKey); // Save to global masterKey var.

} // End of loadKey()

void xorCrypt(unsigned char *iv_hex, unsigned char *plaintext, unsigned char *ciphertext, int size)
{
    unsigned char iv[IV_SIZE];
    hexToBytes((char*)iv_hex, IV_SIZE, iv);
    
    // xor masterKey with Iv to generate the key for encryption/decryption.
    unsigned char key_iv[KEY_SIZE];
    for(int i = 0; i < KEY_SIZE; i++)
    {
        key_iv[i] = masterKey[i] ^ iv[i % IV_SIZE];
    }

    // Encrypt/Decrypt plaintext/ciphertext.
    for(int i = 0; i < size; i++)
    {
        ciphertext[i] = plaintext[i] ^ key_iv[i % KEY_SIZE];
    }
    ciphertext[size] = '\0';

} // End of xorCrypt()

void printHeader(char *argv[])
{
    spacer(1);
    printf("\t\tPassword Vault\n");
    spacer(1);

    char *vault_name = argv[1];
    char *key_name = argv[2];

    // Compare the first 2 characters of the strings to "./" || ".\\"
    // If they match make the pointer start pointing at index 2.
    if(strncmp(vault_name, ".\\", 2) == 0 || strncmp(vault_name, "./", 2) == 0)
        vault_name += 2;
    if(strncmp(key_name, ".\\", 2) == 0 || strncmp(key_name, "./", 2) == 0)
        key_name += 2;

    printf("Vault: %s\n", vault_name);
    printf("Key: %s\n", key_name);
    spacer(2);
} // End of printHeader()

short menuSelection()
{
    printf("0. Exit\n");
    printf("1. Add Entry\n");
    printf("2. Retrieve Entry\n");
    printf("3. List Sites\n");
    printf("4. Delete Entry\n");

    bool selectionMade = false;

    while(selectionMade != true)
    {
        short choice = -1;
        spacer(2);
        printf("> ");
        scanf("%hd", &choice);
        
        // Consume newline in stdin buffer
        int c;
        while((c = getchar()) != '\n' && c != EOF);

        // Check user input.
        if(choice < 0 || choice > 4)
        {
            printf("\033[0;31mWrong Menu Selection.\033[0m\n");
            printf("\033[0;31mChoose between 0-4 (inclusive).\033[0m\n");
        }
        else
        {
            spacer(1);
            return choice;
        }

    } // End of while()

    return 0;

} // End of menuSelection()

void addEntry()
{
    // Variable for adding to file
    unsigned char site_name[SITE_SIZE], user[USER_SIZE], password[PASS_SIZE];
    char iv[(IV_SIZE * 2 + 1)];
    // Ask for user input.
    addEntryUserInput(site_name, iv, user, password);

    // Length of Inputs
    int user_len = strlen((char *)user);
    int pass_len = strlen((char *)password);

    // Open File and check for succesfull openning.
    FILE *vault = fopen(vault_file_name, "a");
    fileOpenedSuccesfully(vault);
    if(errorFound) return;

    // Encrypt user and password before adding to file.
    unsigned char enc_user[USER_SIZE], enc_password[PASS_SIZE];
    xorCrypt((unsigned char*)iv, password, enc_password, pass_len);
    xorCrypt((unsigned char*)iv, user, enc_user, user_len);

    // Convert encrypted strings to hexadecimal.
    char enc_user_hex[(USER_SIZE * 2) + 1], enc_pass_hex[(PASS_SIZE * 2) + 1];
    byteToHex(enc_user, user_len, enc_user_hex);
    byteToHex(enc_password, pass_len, enc_pass_hex);

    // Write encrypted hexadecimal strings to vault file.
    fprintf(vault, "%s|%s|%s|%s\n", site_name, iv, enc_user_hex, enc_pass_hex);
    fclose(vault);

    printf("\033[0;32mEntry added successfully!\033[0m\n");
    spacer(1);

} // End of addEntry()

void addEntryUserInput(unsigned char *site_name, char *iv, unsigned char *user, unsigned char *password)
{
    // Ask for site name.
    printf("Name of the site you wish to save credentials.\n");
    printf("> ");
    fgets((char *)site_name, SITE_SIZE, stdin);
    site_name[strcspn((char *)site_name, "\n")] = '\0';
    spacer(2);

    // Generate Initialization vector as characters.
    generateIV(iv);

    // Ask for username.
    printf("Enter username for %s.\n", site_name);
    printf("> ");
    fgets((char *)user, USER_SIZE, stdin);
    user[strcspn((char *)user, "\n")] = '\0';
    spacer(2);

    // Ask for password.
    printf("Enter password for %s.\n", site_name);
    printf("> ");
    fgets((char *)password, PASS_SIZE, stdin);
    password[strcspn((char *)password, "\n")] = '\0';
    spacer(2);

} // addEntryUserInput()

void listSites()
{
    FILE *vault = fopen(vault_file_name, "r");
    fileOpenedSuccesfully(vault);
    if(errorFound) return;

    printf("Site list.\n");
    spacer(2);

    checkSitesInFile(vault);

    spacer(1);
    fclose(vault); // Close file.
    
} // End of listSites()

short checkSitesInFile(FILE * vault)
{
    int c;
    int i = 0;
    unsigned char site[SITE_SIZE];
    short site_num = 0;

    // Read throught the file until '|' is found.
    while((c = fgetc(vault)) != EOF)
    {
        if(c == '|')
        {
            // Save characters into string and print site name.
            site[i] = '\0';
            site_num++;
            i = 0; // Reset indexing variable.
            
            // Print site name.
            printf("%hd. %s\n", site_num, site);

            // Skip to next line
            int skip;
            while((skip = fgetc(vault)) != '\n' && skip != EOF);
        }
        else
            site[i++] = c;

    } // End of while()

    if(site_num == 0)
        printf("No Sites in file.\n");

    return site_num;

} // CheckSitesInFile()

void retrieveEntry()
{
    FILE *vault = fopen(vault_file_name, "r");
    fileOpenedSuccesfully(vault);
    if(errorFound) return;

    short site_num = checkSitesInFile(vault);
    if(site_num < 1)
    {
        printf("No sites on file.\n");
        spacer(1);
        fclose(vault);
        return;
    }

    printf("Pick the number of the site that you want to retrieve.\n");
    short choice = retrivalChoice(site_num);
    rewind(vault);

    short line_num = 1;
    // If not at correct line number go to the next one until we are at the right one
    if(line_num != choice)
    {
        for(; line_num < choice; line_num++)
        {
            int skip;
            while((skip = fgetc(vault)) != '\n' && skip != EOF);
        }
    }

    // Variables for separation of the target file line.
    char site[SITE_SIZE], enc_user_hex[(USER_SIZE * 2) + 1], enc_pass_hex[(PASS_SIZE * 2) + 1];
    unsigned char iv[(IV_SIZE * 2) + 1];
    
    // Separate the line into it respectives strings for decription.
    int c;
    int index = 0;
    short built = 1;
    /*
        built = 1: Building site string.
        built = 2: Building Initialization Vector string.
        built = 3: Building Encrypted Username string.
        built = 4: Building Encrypted Password string.
        built = 5: Have reach the end of the target file line.
    */
    while((c = fgetc(vault)) != EOF && built != 5)
    {
        switch(built)
        {
            case 1:
                if(c == '|')
                {
                    site[index] = '\0';
                    index = 0;
                    built++;
                }
                else
                    site[index++] = c;
                break;
            case 2:
                if(c == '|')
                {
                    iv[index] = '\0';
                    index = 0;
                    built++;
                }
                else
                    iv[index++] = c;
                break;
            case 3:
                if(c == '|')
                {
                    enc_user_hex[index] = '\0';
                    index = 0;
                    built++;
                }
                else
                    enc_user_hex[index++] = c;
                break;
            case 4:
                if(c == '\n')
                {
                    enc_pass_hex[index] = '\0';
                    index = 0;
                    built++;
                }
                else
                    enc_pass_hex[index++] = c;
                break;

        } // End of switch()

    } // End of while

    // Close the file since is not needed anymore.
    fclose(vault);

    if(built != 5)
    {
        printf("\033[0;31mError building site information.\033[0m\n");
        spacer(1);
        errorFound = true;
        return; 
    }

    // Length of encrypted hexadecimal strings
    int user_len = strlen(enc_user_hex) / 2;
    int pass_len = strlen(enc_pass_hex) / 2;

    // Buffers for encrypted bytes and decrypted text
    unsigned char enc_user[USER_SIZE], enc_password[PASS_SIZE];
    unsigned char user[USER_SIZE], password[PASS_SIZE];

    // Convert encrypted hexadecimal strings into bytes
    hexToBytes(enc_user_hex, user_len, enc_user);
    hexToBytes(enc_pass_hex, pass_len, enc_password);

    // Decrypt username and password
    xorCrypt(iv, enc_user, user, user_len);
    xorCrypt(iv, enc_password, password, pass_len);

    // Display the retrieved entry
    printf("\033[0;32mInformation retrieved successfully.\033[0m\n");
    spacer(1);
    printf("Retrieved Entry\n");
    spacer(2);
    printf("Site: %s\n", site);
    printf("Username: %s\n", user);
    printf("Password: %s\n", password);
    spacer(1);


} // End of retrieveEntry()

short retrivalChoice(short site_num)
{
    short choice = 0;
    while(choice == 0)
    {
        spacer(2);
        printf("> ");
        scanf("%hd", &choice);

        // Consume newline in stdin buffer
        int c;
        while((c = getchar()) != '\n' && c != EOF);

        if(choice < 1 || choice > site_num)
        {
            printf("\033[0;31mWrong site selection.\033[0m\n");
            printf("Pick a number between 1-%hd to retrieve that site information.\n", site_num);
            choice = 0;
        }

    } // End of while()

    return choice;
} // End of retrivalChoice()

void deleteEntry()
{
    FILE *vault = fopen(vault_file_name, "r");
    fileOpenedSuccesfully(vault);
    if(errorFound) return;

    short site_num = checkSitesInFile(vault);
    if(site_num < 1)
    {
        printf("No sites on file.\n");
        spacer(1);
        fclose(vault);
        return;
    }

    printf("Pick the number of the site that you want to delete.\n");
    short choice = retrivalChoice(site_num);
    rewind(vault);

    FILE *temp = fopen("temp_vault.txt", "w");
    if(temp == NULL)
    {
        printf("\033[0;31mError opening temporary vault file.\033[0m\n");
        printf("Exiting Program...\n");
        spacer(1);
        fclose(vault);
        errorFound = true;
        return;
    }

    char buffer[256];
    short line_num = 1;

    while(fgets(buffer, sizeof(buffer), vault) != NULL)
    {
        if(line_num != choice)
            fputs(buffer, temp);

        line_num++;
    }

    fclose(vault);
    fclose(temp);

    if(remove(vault_file_name) != 0)
    {
        printf("\033[0;31mError deleting original vault file.\033[0m\n");
        spacer(1);
        errorFound = true;
        return;
    }

    if(rename("temp_vault.txt", vault_file_name) != 0)
    {
        printf("\033[0;31mError renaming temporary vault file.\033[0m\n");
        spacer(1);
        errorFound = true;
        return;
    }

    printf("\033[0;32mEntry deleted successfully!\033[0m\n");
    spacer(1);
} // End of deleteEntry()