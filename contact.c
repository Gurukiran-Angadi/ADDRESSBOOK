#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook,int sortChoice) 
{
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("                          LIST THE CONTACTS\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n");
    // Sort contacts based on the chosen criteria
    Contact temp;
    // Outer loop selects one contact at a time
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        // Inner loop compares the selected contact with remaining contacts
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            if ((sortChoice == 1 && strcmp(addressBook->contacts[i].name,addressBook->contacts[j].name) > 0) ||
                (sortChoice == 2 && strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone) > 0) ||
                (sortChoice == 3 && strcmp(addressBook->contacts[i].email,addressBook->contacts[j].email) > 0))
            {
                // Swap contacts
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }
    // Print table header for contact details
    printf("|----------------------|-----------------|---------------------------|\n");
    printf("| %-20s | %-15s | %-25s |\n", "Name", "Phone", "Email");
    printf("|----------------------|-----------------|---------------------------|\n");

    // Loop through all stored contacts
    for (int i = 0; i < addressBook->contactCount; i++){

        printf("| %-20s | %-15s | %-25s |\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

    }
    printf("|----------------------|-----------------|---------------------------|\n");
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    // Check if address book is full
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("               CREATE THE CONTACTS\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    if (addressBook->contactCount >= 100) {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    // Get pointer to new contact position
    Contact *c = &addressBook->contacts[addressBook->contactCount];

    // -------- NAME --------
    printf("Enter name: ");
    scanf(" %[^\n]", c->name);

    // Validate name (only letters and spaces)
    for (int i = 0; c->name[i] != '\0'; i++) {
        char ch = c->name[i];
        if (!((ch >= 'A' && ch <= 'Z') ||(ch >= 'a' && ch <= 'z') || ch == ' ')) {
            printf("Invalid name! Only alphabets and spaces allowed.\n");
            return;
        }
    }

    // -------- PHONE --------
    printf("Enter phone number: ");
    scanf(" %[^\n]", c->phone);

    // Validate phone: only digits and length must be exactly 10
    int count = 0;

    for (int i = 0; c->phone[i] != '\0'; i++) {
        if (!(c->phone[i] >= '0' && c->phone[i] <= '9')) {
            printf("Invalid phone number! Only digits allowed.\n");
            return;
        }
        count++;
    }

    if (count != 10) {
        printf("Invalid phone number! Must be exactly 10 digits.\n");
        return;
    }


    // -------- EMAIL --------
    printf("Enter email: ");
    scanf(" %[^\n]", c->email);

    // Validate email (@ and .com)
    int hasAt = 0;
    int len = strlen(c->email);

    for (int i = 0; c->email[i] != '\0'; i++) {
        if (c->email[i] == '@') {
            hasAt = 1;
            break;
        }
    }

    if (!hasAt || len < 4 || strcmp(c->email + len - 4, ".com") != 0) {
        printf("Invalid email! Must contain '@' and end with .com\n");
        return;
    }

    // Increase contact count
    addressBook->contactCount++;
    saveContactsToFile(addressBook);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("           Contact added successfully.\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n"); 
    printf("Contact added successfully.\n");
    
}

void searchContact(AddressBook *addressBook) 
{
    // Variable declarations
    int choice, i, flag = 0;  // choice: search option, flag: match found or not
    char name[50], number[20], email[50]; // Buffers for search input
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("               SEARCH THE CONTACTS\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("search by : \n");
    printf("1. Name\n");
    printf("2. contact Number\n");
    printf("3. Email\n");
    printf("\nEnter your choice(1-3) : ");
    if (scanf("%d", &choice) != 1){
        printf("Invalid input. Please enter numbers only.\n");
        while (getchar() != '\n'); // clear buffer
        return;
    }

    // Validate user choice
    if (choice <= 0 || choice >= 4)
    {
        printf("Invalid choice.\n");
        return;
    }

    // Search by Name
    if (choice == 1)
    {
        // Read name to be searched
        printf("Enter name : ");
        scanf(" %[^\n]", name);
        printf("\n");

        // Traverse all contacts
        for (i = 0; i < addressBook->contactCount; i++)
        {
            // Check if entered name is present in contact name
            char *res = strstr(addressBook->contacts[i].name, name);

            // If match found, print contact details
            if (res != NULL)
            {
                flag = 1;
                printf("| %-20s | %-15s | %-25s |\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    // Search by Contact Number
    if (choice == 2)
    {
        // Read contact number to be searched
        printf("Enter the contact number : ");
        scanf(" %[^\n]", number);
        printf("\n");

        // Traverse all contacts
        for (i = 0; i < addressBook->contactCount; i++)
        {
            // Check if entered number is present in contact phone
            char *res = strstr(addressBook->contacts[i].phone, number);

            // If match found, print contact details
            if (res != NULL)
            {
                flag = 1;
                printf("| %-20s | %-15s | %-25s |\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    // Search by Email
    if (choice == 3)
    {
        // Read email to be searched
        printf("Enter the email : ");
        scanf(" %[^\n]", email);
        printf("\n");

        // Traverse all contacts
        for (i = 0; i < addressBook->contactCount; i++)
        {
            // Check if entered email is present in contact email
            char *res = strstr(addressBook->contacts[i].email, email);

            // If match found, print contact details
            if (res != NULL)
            {
                flag = 1;
                printf("| %-20s | %-15s | %-25s |\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }
}

void editContact(AddressBook *addressBook)
{
    // Variable declarations
    int choice, i, flag = 0, matchindex = -1;
    char name[50], number[20], email[50];
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("                EDIT THE CONTACTS\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    // Display search menu
    printf("search by : \n");
    printf("1. Name\n");
    printf("2. contact Number\n");
    printf("3. Email\n");
    printf("\nEnter your choice(1-3) : ");
    if (scanf("%d", &choice) != 1){
        printf("Invalid input. Please enter numbers only.\n");
        while (getchar() != '\n'); // clear buffer
        return;
    }

    // Validate search choice
    if (choice <= 0 || choice >= 4)
    {
        printf("Invalid choice.\n");
        return;
    }

    // Array to store indexes of matched contacts
    int index[100];
    int indexcount = 0;

    /* -------- Search by Name -------- */
    if (choice == 1)
    {
        // Read name to search
        printf("Enter name : ");
        scanf(" %[^\n]", name);
        printf("\n");

        // Search all contacts for matching name
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].name, name);

            // If match found, store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
                printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }
        

        // If no contact found
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    /* -------- Search by Phone Number -------- */
    if (choice == 2)
    {
        // Read phone number to search
        printf("Enter the contact number : ");
        scanf(" %[^\n]", number);
        printf("\n");

        // Search all contacts for matching phone number
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].phone, number);

            // If match found, store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
                printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact found
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    /* -------- Search by Email -------- */
    if (choice == 3)
    {
        // Read email to search
        printf("Enter the email : ");
        scanf(" %[^\n]", email);
        printf("\n");

        // Search all contacts for matching email
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].email, email);

            // If match found, store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
                printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact found
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    // Ask user which matched contact to edit
    int edit;
    printf("\nEnter index number to edit : ");
    scanf("%d", &edit);

    // Validate selected index
    if (edit < 1 || edit > indexcount)
    {
        printf("Invalid index.\n");
        return;
    }

    // Get actual index of contact in address book
    matchindex = index[edit - 1];

    // Display edit options
    printf("Edit by : \n");
    printf("1. Name\n");
    printf("2. contact Number\n");
    printf("3. Email\n");
    printf("\nEnter your choice(1-3) : ");
    scanf("%d", &choice);

    // Safety check
    if (matchindex == -1)
    {
        printf("Contact not found\n");
        return;
    }

    /* -------- Edit Name -------- */
    if (choice == 1)
    {
        // Read new name
        printf("\nEnter new name: ");
        scanf(" %[^\n]", addressBook->contacts[matchindex].name);

        // Validate name (alphabets and spaces only)
        for (int j = 0; addressBook->contacts[matchindex].name[j] != '\0'; j++)
        {
            char c = addressBook->contacts[matchindex].name[j];
            if (!((c >= 'A' && c <= 'Z') ||
                  (c >= 'a' && c <= 'z') ||
                  (c == ' ')))
            {
                printf("Invalid name! Only alphabets and spaces allowed.\n");
                return;
            }
        }

    }

    /* -------- Edit Phone Number -------- */
    if (choice == 2)
    {
        int valid;
        while (1)
        {
            valid = 1;

            printf("Enter new phone (10 digits): ");
            scanf(" %[^\n]", addressBook->contacts[matchindex].phone);

            int len = strlen(addressBook->contacts[matchindex].phone);

            // Check length exactly 10
            if (len != 10)
            {
                printf("Invalid phone number! Must be exactly 10 digits.\n");
                continue;
            }

            // Check digits only
            for (int j = 0; j < len; j++)
            {
                char c = addressBook->contacts[matchindex].phone[j];
                if (c < '0' || c > '9')
                {
                    printf("Invalid phone number! Only digits allowed.\n");
                    valid = 0;
                    break;
                }
            }

            // Exit loop if valid
            if (valid)
                break;
        }
    }
    /* -------- Edit Email -------- */
    if (choice == 3)
    {
        // Read new email
        printf("Enter new email: ");
        scanf(" %[^\n]", addressBook->contacts[matchindex].email);

        char *e = addressBook->contacts[matchindex].email;
        int len = strlen(e);
        int hasAt = 0;

        // Check for '@' symbol
        for (int j = 0; e[j] != '\0'; j++)
        {
            if (e[j] == '@')
                hasAt = 1;
        }

        // Validate email format
        if (!hasAt || len < 4 || strcmp(e + len - 4, ".com") != 0)
        {
            printf("Invalid email! Must contain '@' and end with .com\n");
            return;
        }
    }
    saveContactsToFile(addressBook);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("          Contact updated successfully.\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n"); 
}

void deleteContact(AddressBook *addressBook)
{
    // Variable declarations
    int choice, i, flag = 0;
    char name[50], number[20], email[50], ch;
    
    // Array to store indexes of matched contacts
    int index[100];
    int indexcount = 0;

    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("              DELETE THE CONTACTS\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    // Display delete search menu
    printf("search by : \n");
    printf("1. Name\n");
    printf("2. contact Number\n");
    printf("3. Email\n");
    printf("\nEnter your choice(1-3) : ");
    if (scanf("%d", &choice) != 1){
        printf("Invalid input. Please enter numbers only.\n");
        while (getchar() != '\n'); // clear buffer
        return;
    }

    // Validate user choice
    if (choice <= 0 || choice >= 4)    
    {
        printf("Invalid choice.\n");
        return;
    }

    /* -------- Search by Name -------- */
    if (choice == 1)
    {
        // Read name to search
        printf("Enter name : ");
        scanf(" %[^\n]", name);
        printf("\n");

        // Search contacts by name
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].name, name);

            // If match found, store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
          printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    /* -------- Search by Phone Number -------- */
    if (choice == 2)
    {
        // Read phone number to search
        printf("Enter the contact number : ");
        scanf(" %[^\n]", number);
        printf("\n");

        // Search contacts by phone number
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].phone, number);

            // If match found, store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
          printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    /* -------- Search by Email -------- */
    if (choice == 3)
    {
        // Read email to search
        printf("Enter the email : ");
        scanf(" %[^\n]", email);
        printf("\n");

        // Search contacts by email
        for (i = 0; i < addressBook->contactCount; i++)
        {
            char *res = strstr(addressBook->contacts[i].email, email);

            // If match found,store index and display contact
            if (res != NULL)
            {
                flag = 1;
                index[indexcount++] = i;
          printf("%d| %-20s | %-15s | %-25s |\n",indexcount,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
        }

        // If no contact matched
        if (flag == 0)
        {
            printf("Contact not found.\n");
            return;
        }
    }

    // Ask confirmation before deleting
    printf("\nDo you want to delete it ('y' or 'Y' for yes) : ");
    scanf(" %c", &ch);

    // If user does not confirm, exit
    if (ch != 'y' && ch != 'Y')
    {
        return;
    }

    printf("\n");

    // Ask which matched contact to delete
    int delete;
    printf("Enter index number to delete : ");
    scanf("%d", &delete);

    // Validate index number
    if (delete < 1 || delete > indexcount)
    {
        printf("Invalid index.\n");
        return;
    }

    // Get actual index of contact to delete
    int matchindex = index[delete - 1];

    // Delete the selected contact
    switch (choice)
    {
        case 1:
        case 2:
        case 3:
            // Shift contacts left to overwrite deleted contact
            for (i = matchindex; i < addressBook->contactCount - 1; i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1];
            }

            // Decrease contact count
            addressBook->contactCount--;

            // Confirm deletion
            printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
            printf("          Contact deleted successfully.\n");
            printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n"); 
            saveContactsToFile(addressBook);
            break;
    }
}
