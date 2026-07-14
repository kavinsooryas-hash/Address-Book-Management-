#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "populate.c"

void listContacts(AddressBook *addressBook)
{
	//list all the contacts..
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }

    printf("\n----- Contact List -----\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }
}



void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full\n");
        return;
    }

    Contact newContact;

    // Name input
    while(1)
    {
        printf("Enter name: ");
        scanf(" %[^\n]", newContact.name);

        int valid = 1;

        for(int i = 0; newContact.name[i] != '\0'; i++)
        {
            if(!(isalpha(newContact.name[i]) || newContact.name[i] == ' '))
            {
                valid = 0;
                break;
            }
        }

        if(valid)
            break;
        else
            printf("Invalid name! Only letters allowed.\n");
    }

    // Phone input
    while(1)
    {
        printf("Enter phone: ");
        scanf(" %[^\n]", newContact.phone);

        int len = strlen(newContact.phone);
        int valid = 1;

        if(len != 10)
            valid = 0;

        for(int i = 0; i < len; i++)
        {
            if(!isdigit(newContact.phone[i]))
            {
                valid = 0;
                break;
            }
        }

        if(valid)
            break;
        else
            printf("Invalid phone! Must be 10 digits.\n");
    }

    // Email input
    while(1)
    {
        printf("Enter email: ");
        scanf(" %[^\n]", newContact.email);

        if(strchr(newContact.email, '@') && strchr(newContact.email, '.'))
            break;
        else
            printf("Invalid email! Must contain @ and .\n");
    }

    // Store contact
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;

    printf("Contact added successfully!\n");
}



void searchContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }

    char searchName[50];
    int found = 0;

    printf("Enter name to search: ");
    scanf(" %[^\n]", searchName);

    printf("\nMatching Contacts:\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, searchName) != NULL)
        {
            printf("\nIndex : %d\n", i);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if(!found)
        printf("No matching contacts found\n");
}

void editContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }

    char searchName[50];
    int found = 0;

    printf("Enter name to edit: ");
    scanf(" %[^\n]", searchName);

    // Show matches
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, searchName) != NULL)
        {
            printf("\nIndex : %d\n", i);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if(!found)
    {
        printf("No matching contacts found\n");
        return;
    }

    int index;
    printf("\nEnter index to edit: ");
    scanf("%d", &index);

    if(index < 0 || index >= addressBook->contactCount)
    {
        printf("Invalid index\n");
        return;
    }

    printf("\nEditing Contact...\n");

    printf("Enter new name: ");
    scanf(" %[^\n]", addressBook->contacts[index].name);

    printf("Enter new phone: ");
    scanf(" %[^\n]", addressBook->contacts[index].phone);

    printf("Enter new email: ");
    scanf(" %[^\n]", addressBook->contacts[index].email);

    printf("Contact updated successfully!\n");
}

void deleteContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }

    char searchName[50];
    int found = 0;

    printf("Enter name to delete: ");
    scanf(" %[^\n]", searchName);

    // Show matches
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, searchName) != NULL)
        {
            printf("\nIndex : %d\n", i);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if(!found)
    {
        printf("No matching contacts found\n");
        return;
    }

    int index;
    printf("\nEnter index to delete: ");
    scanf("%d", &index);

    if(index < 0 || index >= addressBook->contactCount)
    {
        printf("Invalid index\n");
        return;
    }

    // Shift left
    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}
