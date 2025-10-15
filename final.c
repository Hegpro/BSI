#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <ctype.h>
#include <time.h>

typedef struct user{
    char user_name[15],password[9];
    char color[10];
}USER;

typedef struct book{
    char title[50];
    char author[50];
    char theme[20];
    char gener[20];
    int stock;
    int price;
    int sales;
}BOOK;

void menu();

void to_lowercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int validate_username(const char *username) {
    for (int i = 0; i < strlen(username); ++i) {
        if (username[i] == ' '){ 
            return 0; 
        }
    }
    return 1;
}

void registration() {
    USER user;
    FILE *fp;
    char username[15];
    int user_exists = 0;

    fp = fopen("login.bin", "ab+");

    if (fp == NULL) {
        printf("File not found. Registration cannot proceed.\n");
        return;
    }

    // --- Username Input and Validation ---
    while (1) {
        user_exists = 0;

        printf("Enter the username: ");
        fgets(username, sizeof(username), stdin);

        // Remove the trailing newline character
        size_t len = strlen(username);
        if (len > 0 && username[len - 1] == '\n') {
            username[len - 1] = '\0';
        }

        if (strlen(username) == 0) {
            printf("Username cannot be empty. Try again.\n");
            continue;
        }

        if (!validate_username(username)) {
            printf("Spaces are not allowed in the username. Try again.\n");
            continue;
        }

        rewind(fp);  // Move the file pointer to the start of the file

        USER existing_user;
        while (fread(&existing_user, sizeof(USER), 1, fp)) {
            if (strcmp(existing_user.user_name, username) == 0) {
                user_exists = 1;
                printf("Username already exists. Try a different username.\n");
                break;
            }
        }

        if (!user_exists) {
            break;
        }
    }

    strcpy(user.user_name, username);

    // --- Password Input and Validation ---
    while (1) {
        printf("Enter the password (exactly 8 characters): ");
        scanf("%8s", user.password);
        while (getchar() != '\n');  // Clear input buffer

        if (strlen(user.password) != 8) {
            printf("Password must be exactly 8 characters. Try again.\n");
        } else {
            break;
        }
    }

    // --- Favorite Color Input and Validation ---
    while (1) {
        printf("Enter your favorite color (only letters allowed): ");
        fgets(user.color, sizeof(user.color), stdin);

        size_t len = strlen(user.color);
        if (len > 0 && user.color[len - 1] == '\n') {
            user.color[len - 1] = '\0';
        }

        if (strlen(user.color) == 0) {
            printf("Favorite color cannot be empty. Try again.\n");
            continue;
        }

        // Validate that the color contains only alphabetic characters
        int valid = 1;
        for (size_t i = 0; i < strlen(user.color); i++) {
            if (!isalpha(user.color[i])) {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Favorite color must contain only letters. Try again.\n");
            continue;
        }

        break;
    }

    // --- Save User Information ---
    if (fwrite(&user, sizeof(USER), 1, fp) != 1) {
        printf("Failed to save registration information.\n");
    } else {
        printf("\n-- Registration successful! --\n");
    }

    fclose(fp);  // Close the file
}

void change_password() {
    USER user;
    FILE *fp, *temp_fp;
    char username[15], new_password[15], favorite_color[15];
    int found = 0;

    fp = fopen("login.bin", "rb");
    if (fp == NULL) {
        printf("File not found. Please register a user first.\n");
        return;
    }

    temp_fp = fopen("temp.bin", "wb");
    if (temp_fp == NULL) {
        printf("Temporary file could not be created.\n");
        fclose(fp);
        return;
    }

    while (!found) {
        // --- Username Input and Validation ---
        while (1) {
            printf("Enter the username: ");
            fgets(username, sizeof(username), stdin);

            size_t len = strlen(username);
            if (len > 0 && username[len - 1] == '\n') {
                username[len - 1] = '\0';
            }

            if (strlen(username) == 0) {
                printf("Username cannot be empty. Try again.\n");
                continue;
            }

            if (!validate_username(username)) {
                printf("Spaces are not allowed in username. Try again.\n");
                continue;
            }

            break; // Username is valid
        }

        // --- Favorite Color Input and Validation ---
        while (1) {
            printf("Enter your favorite color (only letters allowed): ");
            fgets(favorite_color, sizeof(favorite_color), stdin);

            size_t len = strlen(favorite_color);
            if (len > 0 && favorite_color[len - 1] == '\n') {
                favorite_color[len - 1] = '\0';
            }

            if (strlen(favorite_color) == 0) {
                printf("Favorite color cannot be empty. Try again.\n");
                continue;
            }

            // Validate that the color contains only alphabetic characters
            int valid = 1;
            for (size_t i = 0; i < strlen(favorite_color); i++) {
                if (!isalpha(favorite_color[i])) {
                    valid = 0;
                    break;
                }
            }

            if (!valid) {
                printf("Favorite color must contain only letters. Try again.\n");
                continue;
            }

            break;
        }

        found = 0;

        // --- Search for User Information in File ---
        while (fread(&user, sizeof(user), 1, fp)) {
            if (strcmp(favorite_color, user.color) == 0 && strcmp(username, user.user_name) == 0) {
                printf("\n-- Username and security question match --\n");

                found = 1;

                while (1) {
                    printf("Enter the new password (exactly 8 characters): ");
                    fgets(new_password, sizeof(new_password), stdin);

                    size_t len = strlen(new_password);
                    if (len > 0 && new_password[len - 1] == '\n') {
                        new_password[len - 1] = '\0';
                    }

                    if (strlen(new_password) != 8) {
                        printf("Password must be exactly 8 characters. Try again.\n");
                    } else {
                        strcpy(user.password, new_password);
                        printf("\n-- Password changed successfully! --\n");
                        break;
                    }
                }
            }

            fwrite(&user, sizeof(user), 1, temp_fp);
        }

        if (!found) {
            printf("Username or security question is incorrect. Please try again.\n");
        }

        rewind(fp);
    }

    fclose(fp);
    fclose(temp_fp);

    if (remove("login.bin") == 0) {
        rename("temp.bin", "login.bin");
    } else {
        printf("Failed to update the file.\n");
    }
}

void login(){
    USER user;
    FILE *fp;
    char username[15],password[15];
    int login=0;
    fp=fopen("login.bin","rb"); 

    if(fp==NULL){
        printf("No users registered. Please register first.\n");
        fclose(fp);
        return;
    }
    int i=0;
    while(i<3){
        while (1){
            printf("Enter the username: ");
            fgets(username, sizeof(username), stdin);

            // Remove the trailing newline character, if present
            size_t len = strlen(username);
            if (len > 0 && username[len - 1] == '\n') {
            username[len - 1] = '\0';
            }

            if (len == 1) { // Only '\n' was entered
                printf("Username cannot be empty. Try again.\n");
                continue;
            }

            if (!validate_username(username)) {
                printf("Spaces are not allowed in username. Try again.\n");
                continue;
            }

            break; // Username is valid
        }

        printf("Enter the password : ");
        scanf("%s",password);
        printf("\n");

        rewind(fp);
        while(fread(&user,sizeof(user),1,fp)){
            if(strcmp(username,user.user_name)==0 && strcmp(password,user.password)==0){
                login=1;
                break;
            }
        }
            if(login){
                printf("--Login successful--\n");
                printf("\n");
                menu();
                break;
            }
            else{
                printf("Invalid username and password Try again!!\n");
                rewind(fp);
                getchar();
                printf("\n");
            }
    
        i++;
    }    
    fclose(fp);
    if(i>=3){
        printf("\n--It looks like you forgot your password. Going to change password function--\n");
        printf("\n");
        change_password();
    }
}

void addbook() {
    int size;
    printf("How many books do you want to add to the inventory? : ");
    scanf("%d", &size);
    getchar(); // Clear newline left by scanf

    BOOK book;
    FILE *fp;

    fp = fopen("book.bin", "rb+"); // Open file in read and write mode
    if (fp == NULL) {
        printf("File cannot be opened, error found.\n");
        return;
    }

    for (int i = 0; i < size; ++i) {
        printf("\n--- Adding Book %d ---\n", i + 1);

        // --- Book Title ---
        while (1) {
            printf("Enter the book title: ");
            fgets(book.title, sizeof(book.title), stdin);
            book.title[strcspn(book.title, "\n")] = '\0';

            if (strlen(book.title) == 0) {
                printf("Book title cannot be empty. Try again.\n");
                continue;
            }
            break;
        }

        // --- Author ---
        while (1) {
            printf("Enter the author of the book (letters only): ");
            fgets(book.author, sizeof(book.author), stdin);
            book.author[strcspn(book.author, "\n")] = '\0';

            if (strlen(book.author) == 0) {
                printf("Author cannot be empty. Try again.\n");
                continue;
            }

            int valid = 1;
            for (size_t j = 0; j < strlen(book.author); j++) {
                if (!isalpha(book.author[j]) && book.author[j] != ' ') {
                    valid = 0;
                    break;
                }
            }

            if (!valid) {
                printf("Author must contain only letters. Try again.\n");
                continue;
            }
            break;
        }

        // --- Theme ---
        while (1) {
            printf("Enter the theme of the book (letters only): ");
            fgets(book.theme, sizeof(book.theme), stdin);
            book.theme[strcspn(book.theme, "\n")] = '\0';

            if (strlen(book.theme) == 0) {
                printf("Theme cannot be empty. Try again.\n");
                continue;
            }

            int valid = 1;
            for (size_t j = 0; j < strlen(book.theme); j++) {
                if (!isalpha(book.theme[j]) && book.theme[j] != ' ') {
                    valid = 0;
                    break;
                }
            }

            if (!valid) {
                printf("Theme must contain only letters. Try again.\n");
                continue;
            }
            break;
        }

        // --- Genre ---
        while (1) {
            printf("Enter the genre of the book (letters only): ");
            fgets(book.gener, sizeof(book.gener), stdin);
            book.gener[strcspn(book.gener, "\n")] = '\0';

            if (strlen(book.gener) == 0) {
                printf("Genre cannot be empty. Try again.\n");
                continue;
            }

            int valid = 1;
            for (size_t j = 0; j < strlen(book.gener); j++) {
                if (!isalpha(book.gener[j]) && book.gener[j] != ' ') {
                    valid = 0;
                    break;
                }
            }

            if (!valid) {
                printf("Genre must contain only letters. Try again.\n");
                continue;
            }
            break;
        }

        // --- Price ---
        while (1) {
            printf("Enter the price of the book (positive number): ");
            if (scanf("%d", &book.price) == 1) {
                if (book.price > 0) {
                    break;
                } else {
                    printf("Price must be a positive number. Try again.\n");
                }
            } else {
                printf("Invalid input. Please enter a numeric value.\n");
            }
            while (getchar() != '\n'); // Clear input buffer
        }

        // --- Stock ---
        while (1) {
            printf("Enter the stock of the book (positive number): ");
            if (scanf("%d", &book.stock) == 1) {
                if (book.stock > 0) {
                    break;
                } else {
                    printf("Stock must be a positive number. Try again.\n");
                }
            } else {
                printf("Invalid input. Please enter a numeric value.\n");
            }
            while (getchar() != '\n'); // Clear input buffer
        }

        book.sales = 0; // Initialize sales to 0

        // Check if the book already exists
        int found = 0;
        BOOK temp_book;
        rewind(fp); // Move to the beginning of the file

        while (fread(&temp_book, sizeof(BOOK), 1, fp)) {
            if (strcmp(temp_book.title, book.title) == 0) {
                found = 1;
                temp_book.stock += book.stock; // Update the stock
                fseek(fp, -sizeof(BOOK), SEEK_CUR); // Move back to overwrite the record
                fwrite(&temp_book, sizeof(BOOK), 1, fp);
                fflush(fp); // Ensure changes are written to disk
                printf("\nBook '%s' already exists. Stock updated successfully!\n", book.title);
                break;
            }
        }

        // If the book is not found, add it as a new entry
        if (!found) {
            fseek(fp, 0, SEEK_END); // Move to the end of the file
            fwrite(&book, sizeof(BOOK), 1, fp);
            printf("\nBook '%s' added successfully!\n", book.title);
        }
    }

    fclose(fp);
    printf("\n--- All books processed successfully ---\n");
}

void search_by_title() {
    char title[50];
    BOOK book;
    FILE *fp;
    int found = 0;

    fp = fopen("book.bin", "rb");

    if (fp == NULL) {
        printf("File is empty or cannot be opened.\n");
        return;
    }

    while (1) {
        printf("Enter the book title: ");
        fgets(title, sizeof(title), stdin);
        title[strcspn(title, "\n")] = '\0'; // Remove the newline character

        // Check for blank input
        if (strlen(title) == 0) {
            printf("Book title cannot be empty. Please try again.\n");
            continue;
        }

        to_lowercase(title); // Convert to lowercase for case-insensitive comparison
        break;
    }

    while (fread(&book, sizeof(book), 1, fp)) {
        char book_title[50];
        strcpy(book_title, book.title); // Copy the stored title
        to_lowercase(book_title);      // Convert the stored title to lowercase

        if (strcmp(title, book_title) == 0) {
            printf("\n");
            printf("Title : %s\n", book.title);
            printf("Author : %s\n", book.author);
            printf("Theme : %s\n", book.theme);
            printf("Genre : %s\n", book.gener);
            printf("Stock available : %d\n", book.stock);
            printf("Price : %d\n", book.price);
            found = 1;
            printf("\n");
        }
    }

    if (!found) {
        printf("\n-- No books are available with this title --\n");
    }

    fclose(fp);
}

void search_by_author() {
    char author[50];
    BOOK book;
    FILE *fp;
    int found = 0;

    fp = fopen("book.bin", "rb");

    if (fp == NULL) {
        printf("File is empty or cannot be opened.\n");
        return;
    }

    while (1) {
        printf("Enter the Author name: ");
        fgets(author, sizeof(author), stdin);
        author[strcspn(author, "\n")] = '\0'; // Remove the newline character

        // Check for blank input
        if (strlen(author) == 0) {
            printf("Author name cannot be empty. Please try again.\n");
            continue;
        }

        // Validate that the author name contains only alphabetic characters
        int valid = 1;
        for (size_t i = 0; i < strlen(author); i++) {
            if (!isalpha(author[i]) && author[i] != ' ') { // Allow spaces for multiple names
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Author name must contain only letters and spaces. Please try again.\n");
            continue;
        }

        to_lowercase(author); // Convert to lowercase for case-insensitive comparison
        break;
    }

    while (fread(&book, sizeof(book), 1, fp)) {
        char book_author[50];
        strcpy(book_author, book.author); // Copy the stored author name
        to_lowercase(book_author);       // Convert the stored name to lowercase

        if (strcmp(book_author, author) == 0) {
            printf("\n");
            printf("Title : %s\n", book.title);
            printf("Author : %s\n", book.author);
            printf("Theme : %s\n", book.theme);
            printf("Genre : %s\n", book.gener);
            printf("Stock available : %d\n", book.stock);
            printf("Price : %d\n", book.price);
            ++found;
            printf("\n");
        }
    }

    if (found == 0) {
        printf("\n-- No books are available by this author --\n");
    }

    fclose(fp);
}

void search_by_theme() {
    char theme[50];
    BOOK book;
    FILE *fp;
    int found = 0;

    fp = fopen("book.bin", "rb");

    if (fp == NULL) {
        printf("File is empty or cannot be opened.\n");
        return;
    }

    while (1) {
        printf("Enter the Theme of the book you want: ");
        fgets(theme, sizeof(theme), stdin);
        theme[strcspn(theme, "\n")] = '\0'; // Remove the newline character

        // Check for blank input
        if (strlen(theme) == 0) {
            printf("Theme cannot be empty. Please try again.\n");
            continue;
        }

        // Validate that the theme contains only alphabetic characters
        int valid = 1;
        for (size_t i = 0; i < strlen(theme); i++) {
            if (!isalpha(theme[i]) && theme[i] != ' ') { // Allow spaces for multiple words
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Theme must contain only letters and spaces. Please try again.\n");
            continue;
        }

        to_lowercase(theme); // Convert to lowercase for case-insensitive comparison
        break;
    }

    while (fread(&book, sizeof(book), 1, fp)) {
        char book_theme[50];
        strcpy(book_theme, book.theme); // Copy the stored theme
        to_lowercase(book_theme);       // Convert the stored theme to lowercase

        if (strcmp(book_theme, theme) == 0) {
            printf("\n");
            printf("Title : %s\n", book.title);
            printf("Author : %s\n", book.author);
            printf("Theme : %s\n", book.theme);
            printf("Genre : %s\n", book.gener);
            printf("Stock available : %d\n", book.stock);
            printf("Price : %d\n", book.price);
            ++found;
            printf("\n");
        }
    }

    if (found == 0) {
        printf("\n-- No books are available with this Theme --\n");
    }

    fclose(fp);
}

void search_by_gener() {
    char gener[50];
    BOOK book;
    FILE *fp;
    int found = 0;

    fp = fopen("book.bin", "rb");

    if (fp == NULL) {
        printf("File is empty or cannot be opened.\n");
        return;
    }

    while (1) {
        printf("Enter the Genre: ");
        fgets(gener, sizeof(gener), stdin);
        gener[strcspn(gener, "\n")] = '\0'; // Remove the newline character

        // Check for blank input
        if (strlen(gener) == 0) {
            printf("Genre cannot be empty. Please try again.\n");
            continue;
        }

        // Validate that the genre contains only alphabetic characters
        int valid = 1;
        for (size_t i = 0; i < strlen(gener); i++) {
            if (!isalpha(gener[i]) && gener[i] != ' ') { // Allow spaces for multiple words
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Genre must contain only letters and spaces. Please try again.\n");
            continue;
        }

        to_lowercase(gener); // Convert to lowercase for case-insensitive comparison
        break;
    }

    while (fread(&book, sizeof(book), 1, fp)) {
        char book_gener[50];
        strcpy(book_gener, book.gener); // Copy the stored genre
        to_lowercase(book_gener);      // Convert the stored genre to lowercase

        if (strcmp(book_gener, gener) == 0) {
            printf("\n");
            printf("Title : %s\n", book.title);
            printf("Author : %s\n", book.author);
            printf("Theme : %s\n", book.theme);
            printf("Genre : %s\n", book.gener);
            printf("Stock available : %d\n", book.stock);
            printf("Price : %d\n", book.price);
            ++found;
            printf("\n");
        }
    }

    if (found == 0) {
        printf("\n-- No books are available with this Genre --\n");
    }

    fclose(fp);
}

void purchase_book() {
    char title[50], name[50], ph_no[11];
    int copies, ans = 1;
    int total_amount = 0;
    BOOK book;
    FILE *fp, *fp1;

    fp = fopen("book.bin", "rb+");

    if (fp == NULL) {
        printf("File cannot be opened.\n");
        return;
    }

    fp1 = fopen("bill.txt", "w");
    if (fp1 == NULL) {
        printf("Could not create bill file.\n");
        fclose(fp);
        return;
    }

    // Validate customer name input
    while (1) {
        getchar(); // Clear input buffer
        printf("Enter the customer name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) == 0) {
            printf("Customer name cannot be empty. Please try again.\n");
            continue;
        }

        int valid = 1;
        for (size_t i = 0; i < strlen(name); i++) {
            if (!isalpha(name[i]) && name[i] != ' ') { // Allow only letters and spaces
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Customer name must only contain alphabets. Please try again.\n");
            continue;
        }
        break;
    }

    // Validate phone number input
    while (1) {
        printf("Enter the customer phone number: ");
        fgets(ph_no, sizeof(ph_no), stdin);
        ph_no[strcspn(ph_no, "\n")] = '\0';

        if (strlen(ph_no) != 10) {
            printf("Phone number must be exactly 10 digits. Please try again.\n");
            continue;
        }

        int valid = 1;
        for (size_t i = 0; i < strlen(ph_no); i++) {
            if (!isdigit(ph_no[i])) {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Phone number must only contain digits. Please try again.\n");
            continue;
        }
        break;
    }

    fprintf(fp1, "Customer Name: %s\n", name);
    fprintf(fp1, "Phone Number: %s\n\n", ph_no);
    fprintf(fp1, "Purchased Books:\n");
    fprintf(fp1, "------------------------------------------------------------------------\n");
    fprintf(fp1, "| %-30s | %-20s | %-10s |\n", "Title", "Author", "Cost");
    fprintf(fp1, "------------------------------------------------------------------------\n");

    while (ans == 1) {
        int found = 0;

        // Validate book title input
        while (!found) {
            while (1) {
                getchar(); // Clear input buffer
                printf("Enter the book title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                if (strlen(title) == 0) {
                    printf("Book title cannot be empty. Please try again.\n");
                    continue;
                }
                to_lowercase(title);
                break;
            }

            // Validate number of copies input
            while (1) {
                printf("Enter the number of copies you want: ");
                if (scanf("%d", &copies) != 1 || copies <= 0) {
                    printf("Please enter a valid positive number of copies.\n");
                    while (getchar() != '\n'); // Clear invalid input
                    continue;
                }
                break;
            }

            rewind(fp);
            while (fread(&book, sizeof(BOOK), 1, fp)) {
                char stored_title[50];
                strcpy(stored_title, book.title);
                to_lowercase(stored_title);

                if (strcmp(title, stored_title) == 0) {
                    if (copies <= book.stock) {
                        printf("%d copies are available.\n", copies);
                        found = 1;
                        break;
                    } else {
                        printf("%d copies are not available.\n", copies);
                        printf("-- Only %d copies are available --\n", book.stock);
                        found = 0;
                        break;
                    }
                }
            }

            if (found) {
                int cost = book.price * copies;
                total_amount += cost;
                printf("\nTotal cost for this book is: %d\n", cost);
                book.sales += copies;
                book.stock -= copies;

                fseek(fp, -sizeof(BOOK), SEEK_CUR);
                fwrite(&book, sizeof(BOOK), 1, fp);
                fflush(fp);

                fprintf(fp1, "| %-30s | %-20s | %-10d |\n", book.title, book.author, cost);

                if (book.stock <= 3) {
                    printf("\n--- Low Stock Alert ---\n");
                    printf("Book '%s' is running low on stock. Only %d copies left.\n", book.title, book.stock);
                    printf("\n");
                }
                break;
            } else {
                printf("Book not found. Please enter a correct title.\n");
            }
        }

        printf("Do you want to buy more books?\n");
        printf("Enter 1 for 'Yes', 2 for 'No': ");
        if (scanf("%d", &ans) != 1 || (ans != 1 && ans != 2)) {
            printf("Invalid choice. Exiting purchase process.\n");
            ans = 2; // Exit the loop
        }
    }

    fprintf(fp1, "-------------------------------------------------------------\n");
    fprintf(fp1, "\nTotal Amount: %d\n", total_amount);

    printf("\nBill has been generated in 'bill.txt'.\n");

    fclose(fp);
    fclose(fp1);
}

void delete_book() {
    char title_to_delete[50];
    BOOK book;
    FILE *fp, *temp_fp;
    int found = 0;

    fp = fopen("book.bin", "rb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    // Open a temporary file in write mode
    temp_fp = fopen("temp.bin", "wb");
    if (temp_fp == NULL) {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        return;
    }

    // Validate the title input
    while (1) {
        getchar(); // Clear input buffer
        printf("Enter the title of the book to delete: ");
        fgets(title_to_delete, sizeof(title_to_delete), stdin);
        title_to_delete[strcspn(title_to_delete, "\n")] = '\0'; // Remove trailing newline

        if (strlen(title_to_delete) == 0) {
            printf("Book title cannot be blank. Please try again.\n");
            continue;
        }
        break;
    }

    // Iterate through the records in the original file
    while (fread(&book, sizeof(BOOK), 1, fp)) {
        if (strcmp(book.title, title_to_delete) == 0) {
            found = 1; // Mark that the book was found
        } else {
            fwrite(&book, sizeof(BOOK), 1, temp_fp); // Copy other records to temp file
        }
    }

    fclose(fp);
    fclose(temp_fp);

    if (found) {
        // Replace the original file with the temporary file
        remove("book.bin");
        rename("temp.bin", "book.bin");
        printf("Book '%s' deleted successfully.\n", title_to_delete);
    } else {
        // If no book was found, delete the temporary file
        remove("temp.bin");
        printf("Book '%s' not found.\n", title_to_delete);
    }
    printf("\n");
}

void display_sales_stats() {
    FILE *fp;
    BOOK book, high_selling, low_selling;
    int first_book = 1; // Flag to check if it's the first record being read

    fp = fopen("book.bin", "rb");
    if (fp == NULL) {
        printf("Error: Could not open the file.\n");
        return;
    }

    while (fread(&book, sizeof(BOOK), 1, fp)) {
        if (first_book) {
            high_selling = book;
            low_selling = book;
            first_book = 0; // First book processed
        } else {
            if (book.sales > high_selling.sales) {
                high_selling = book;
            }
            if (book.sales < low_selling.sales) {
                low_selling = book;
            }
        }
    }

    fclose(fp);

    if (first_book) {
        printf("No books found in the inventory.\n");
        return;
    }

    printf("\n--- Sales Statistics ---\n");

    // High Selling Book Details
    printf("\nHigh Selling Book:\n");
    if (high_selling.sales > 0) {
        printf("Title: %s\nAuthor: %s\nTheme: %s\nGenre: %s\nPrice: %d\nStock: %d\nSales: %d\n",
               high_selling.title, high_selling.author, high_selling.theme, high_selling.gener,
               high_selling.price, high_selling.stock, high_selling.sales);
    } else {
        printf("No book has been sold yet.\n");
    }

    // Low Selling Book Details
    printf("\nLow Selling Book:\n");
    if (low_selling.sales > 0) {
        printf("Title: %s\nAuthor: %s\nTheme: %s\nGenre: %s\nPrice: %d\nStock: %d\nSales: %d\n",
               low_selling.title, low_selling.author, low_selling.theme, low_selling.gener,
               low_selling.price, low_selling.stock, low_selling.sales);
    } else {
        printf("No book has been sold yet.\n");
    }
    printf("\n");
}

void inventory() {
    BOOK book;
    FILE *fp;

    fp = fopen("book.bin", "rb");

    if (fp == NULL) {
        printf("Error: File cannot be opened or does not exist.\n");
        return;
    }

    printf("\n--- Inventory ---\n");
    int record_count = 0; // To track the number of records in the inventory

    while (fread(&book, sizeof(BOOK), 1, fp)) {
        record_count++;
        printf("Title   : %s\n", book.title);
        printf("Author  : %s\n", book.author);
        printf("Theme   : %s\n", book.theme);
        printf("Genre   : %s\n", book.gener);
        printf("Price   : %d\n", book.price);
        printf("Stock   : %d\n", book.stock);
        printf("-----------------------------\n");
    }

    fclose(fp);

    if (record_count == 0) {
        printf("Inventory is empty. No books found.\n");
    }
}


int main(){
    int op;
while(1){
    while(1){
        printf("\n1.Registration\n2.Login\n3.Change password\n");
        printf("Select one option : ");
        scanf("%d",&op);
        getchar();
        printf("\n");
        switch(op){
            case 1:{
               registration();
               break;
            }
            case 2:{
                login();
                break;
            }
            case 3:{
                change_password();
                break;
            }
           
            default:printf("Invalid option. Please try again.\n");
        }
    }
    

    return 0;
}
}

void menu(){
    int opt;
    while (1) {
        printf("1.Add book\n2.Search book\n3.Purchase book\n4.Delete book\n5.Sales state\n6.Display all books\n7.Logout\n");
        printf("Enter the option: ");
        if (scanf("%d", &opt) != 1) { // Validate input
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        switch (opt) {
            case 1: {
                addbook();
                printf("\n");
                break;
            }
            case 2: {
                int optn;
                printf("\nSEARCH BY\n");
                printf("1.Title\n2.Author\n3.Theme\n4.Genre\n");
                printf("Enter one option: ");
                if (scanf("%d", &optn) != 1) { // Validate input
                    printf("Invalid input. Please enter a number.\n");
                    while (getchar() != '\n'); // Clear the input buffer
                    continue;
                }

                switch (optn) {
                    case 1:
                        search_by_title();
                        printf("\n");
                        break;
                    case 2:
                        search_by_author();
                        printf("\n");
                        break;
                    case 3:
                        search_by_theme();
                        printf("\n");
                        break;
                    case 4:
                        search_by_gener();
                        printf("\n");
                        break;
                    default:
                        printf("Invalid choice. Please select between 1 and 4.\n");
                        break;
                }
                break;
            }
            case 3: {
                purchase_book();
                break;
            }
            case 4: {
                delete_book();
                break;
            }
            case 5:{
                display_sales_stats();
                break;
            }
            case 6:{
                inventory();
                break;
            }
            case 7: {
                printf("\n--Logout successfully--\n");
                exit(0);
            }
            default: {
                printf("Invalid option. Please select between 1 and 5.\n");
                break;
            }
        }
    }
}
