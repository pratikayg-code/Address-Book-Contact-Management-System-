#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"


int validateName(char name[])
{
    for(int i=0;name[i]!='\0';i++) 
    {
        if(isalpha(name[i])==0 && name[i]!=' ')  //Check whether each character is an alphabet
        {
            printf("Inavalid name. Please enter a valid name.\n");
            return 0;
        }
    }
    return 1;    //Name contains only alphabets
}

int validatePhone(char phone[],AddressBook *addressBook)
{
    if(strlen(phone)!=10)//check for 10 digit ph num
    {   
        printf("Invalid phone number. Please enter a valid number.\n");
        return 0;
    }
    for(int i=0;phone[i]!='\0';i++)// check for only digits
    {
        if(isdigit(phone[i])==0)
        {
            printf("Invalid phone number. Please enter a valid number.\n");
            return 0;
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)   //check for unique ph num
    {
        if(strcmp(phone,addressBook->contacts[i].phone)==0)
        {
            printf("Phone number already exists. Please enter a unique number.\n");
            return 0;
        }
    }
    return 1;
}

int validateEmail(char email[],AddressBook *addressBook)
{
    int at=0, dot=0;
   for(int i=0;email[i]!='\0';i++)
   {
      if(email[i]>='a'&& email[i]<='z' || 
        (email[i]>='0' && email[i]<='9')|| 
        (email[i]=='@') || (email[i]=='.'))//check for valid characters in email
      {
        if(email[i]=='@')//checking @ in email
        {
            at++;  //only one @ is allowed in email, so if more than 1 then its invalid email
        }
        if(email[i]=='.')//checking . in email
        {
            dot++;    //only one . is allowed in email, so if more than 1 then its invalid email
        }
      }
      else
      {
        printf("Invalid email. Please enter a valid email id.\n");
        return 0;
      }
    }
    if(at!=1 || dot!=1)//check for . and @, if not present or more than 1 then its invalid email
    {
        printf("Invalid email. Please enter a valid email id.\n");
        return 0;
    }
    
    for(int i=0;i<addressBook->contactCount;i++)  //chec for unique email id
    {
        if(strcmp(email,addressBook->contacts[i].email)==0)
        {
            printf("Email id already exists. Please enter a unique email.\n");
            return 0;
        }
    }
    return 1;
}

void listContacts(AddressBook *addressBook,int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    switch(sortCriteria)
    {
        case 1:   //listing con details according to names 
            printf("Sorting by name\n");
            for(int i=0;i<addressBook->contactCount-1;i++)
            {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)//compare the names of two contacts
                    {
                        Contact temp=addressBook->contacts[j];//swap the contacts if name of first contact is greater than second contact
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
            }
            printf("%-8s%-20s%-15s%-30s\n", "SI.NO", "Name", "Phone", "Email");
            for(int i=0;i<addressBook->contactCount;i++)  //listing contact details
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            break;
        
        case 2:
        printf("Sorting by Phone\n");   //listing con details according to phone number 
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
        printf("%-8s%-20s%-15s%-30s\n", "SI.NO", "Name", "Phone", "Email");
        for(int i=0;i<addressBook->contactCount;i++)
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            break;

        case 3: 
        printf("Sorting by email_id\n");   //listing con details according to email id
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
                
            }
        }
        printf("%-8s%-20s%-15s%-30s\n", "SI.NO", "Name", "Phone", "Email");
        for(int i=0;i<addressBook->contactCount;i++)
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            break;
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;  //Initialize the contact count to 0
    loadContactsFromFile(addressBook);   //Load previously saved contacts from the file
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
    char phone[20];
    char email[50];
    while(1)//infinte loop until valid name is entered
    {
        printf("Enter the name: ");
        scanf(" %[^\n]", name);
        int res=validateName(name);  //call vadiation function
        if(res==1) 
        {
            break; //if name is valid then stop loop , store name in addressbook
        }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].name,name); //to store the name in addressbook

    while(1)
    {
        printf("Enter the phone number: ");
        scanf(" %[^\n]", phone);
        int res=validatePhone(phone,addressBook);
        if(res==1)  //if res==0 loop repeats until valid ph no.
        {
            break; //if num is valid then stop the loop and store num in addressbook
        }
    
    }
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone); //to store the phone number in addressbook

    while(1) //until valid email id
    {
        printf("Enter the email: ");
        scanf(" %[^\n]", email);
        int res=validateEmail(email, addressBook);  //validation function call
        if(res==1){
            break;  //if num is valid then stop the loop and store num in addressbook
        }
    } 
    strcpy(addressBook->contacts[addressBook->contactCount].email, email); //to store the email in addressbook
    
    addressBook->contactCount++; //increment contact count after adding new contact details
    printf("Contact created successfully\n");
}

int Search_name(AddressBook *addressBook)
{
    char name[50];
    printf("Enter the name: ");
    scanf(" %[^\n]",name);
    int flag=0;   //to check contact is present or not
    int ret=-1;   //store index of contact if its present
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcasecmp(name, addressBook->contacts[i].name)==0) //ignore cases while searching
        {
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            flag++;
            ret=i;
        }
    }
    if(flag==0){
        printf("Contact not found\n");
    }
    if(flag>1){
        printf("Enter the index of contact : ");
        scanf("%d", &ret);
        return ret-1; //return index of contact(ret-1 means index starts from 0 if 
        //user 3 then its actual index is 2)
    }
    return ret; //return index of contact if only one contact is present with that name
}

int Search_phone(AddressBook *addressBook)
{
    char phone[20];
    printf("Enter the phone number:");
    scanf(" %[^\n]",phone);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcasecmp(phone, addressBook->contacts[i].phone)==0)
        {
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    printf("Contact not found\n");
    return -1;
}

int Search_email(AddressBook *addressBook)
{
    char email[50];
    printf("Enter the email id: ");
    scanf(" %[^\n]",email);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcasecmp(email, addressBook->contacts[i].email)==0)
        {
            printf("%-8d%-20s%-15s%-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    printf("Contact not found\n");
    return -1;
}

void searchContact(AddressBook *addressBook,int searchchoice) 
{
    /* Define the logic for search */
    switch(searchchoice)
    {
        case 1: 
        printf("Search by name\n");    //search by name
        Search_name(addressBook);     //call search name function
        break;

        case 2:
        printf("Search by phone\n");   //search by phone number
        Search_phone(addressBook);     //call search ph number function
        break;

        case 3:
        printf("Search by email\n");  // search by email
        Search_email(addressBook);    //call search email function
        
        break;
    }
}

void editContact(AddressBook *addressBook, int editchoice)
{
	/* Define the logic for Editcontact */
    switch(editchoice)
    {
        case 1:
        printf("Edit by name\n");
        int ret=Search_name(addressBook);
        if(ret!=-1)//if contact is present then edit it
        {
            char newname[50];
            while(1)
            {
              printf("Edit the name: ");
              scanf(" %[^\n]",newname);

              if(validateName(newname)==1)//check for valid name
              {
                  strcpy(addressBook->contacts[ret].name,newname);   //store new_name in addressbook
                  printf("Contact name edited successfully\n");   
                  break;        
              }
            }
        }
        break;

        case 2:
        printf("Edit by phone\n"); //edit by ph number
        ret=Search_phone(addressBook); //call search fun to ckeck contact is present or not
        if(ret!=-1)  //if present edit by new_phone
        {
            char newphone[20];
            while(1) //loop runs until entered ph number is valid
            {
                printf("Edit the phone number: ");
                scanf(" %[^\n]",newphone);
            
                if(validatePhone(newphone,addressBook)==1)//valide phone number need to be entered
                {
                   strcpy(addressBook->contacts[ret].phone,newphone);//storing new ph number in addressbook
                   printf("Contact phone number edited successfully\n");
                   break;
                }
            }
        }
        break;

        case 3:
        printf("Edit by email id\n"); //edit by email
        ret=Search_email(addressBook); //call search fun to ckeck contact is present or not
        if(ret!=-1)  //if present edit by email
        {
            char newemail[50];
            while(1)
            {
               printf("Edit the email id: ");
               scanf(" %[^\n]",newemail);

               if(validateEmail(newemail,addressBook)==1) //valid email
               {
                   strcpy(addressBook->contacts[ret].email,newemail); //storing new email in addressbook
                   printf("Contact email id edited successfully\n");
                   break;
               }
            }
        }
        break;
    }
}

void deleteContact(AddressBook *addressBook, int deleteChoice)
{
	/* Define the logic for deletecontact */
    switch(deleteChoice) 
    {
        case 1:
        printf("Delete by name\n");
        int ret=Search_name(addressBook);
        if(ret!=-1)
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully\n");
        }
        
        break;

        case 2:
        printf("Delete by phone number\n");
        ret=Search_phone(addressBook);
        if(ret!=-1)
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully\n");
        }
        
        break;

        case 3:
        printf("Delete by email id\n");
        ret=Search_email(addressBook);
        if(ret!=-1)
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully\n");
        }
        
        break;
    }
}
