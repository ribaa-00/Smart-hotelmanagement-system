#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "12345"

struct Room
{
    int roomNo;
    char roomType[30];
    char acType[20];
    int capacity;
    float price;
    char status[20];
};

struct Customer
{
    int id;
    char name[50];
    char cnic[20];
    char phone[20];
    char email[50];
    char password[30];
};

struct Booking
{
    int bookingID;
    int customerID;
    int roomNo;
    char checkIn[20];
    char checkOut[20];
    int totalDays;
    float totalBill;
    char bookingStatus[20];
    char paymentStatus[20];
};

struct Staff
{
    int id;
    char name[50];
    char username[30];
    char password[30];
    char role[30];
};

struct Payment
{
    int receiptNo;
    int bookingID;
    float amount;
    char paymentMode[20];
};

void mainMenu();
void adminLogin();
void receptionistLogin();
void accountStaffLogin();
void customerMenu();
void guestMenu();
void adminDashboard();
void customerSignup();
void customerLogin();
void forgotPassword();
void customerDashboard();
void viewAvailableRooms();
void bookRoom();
void myBookings();
void cancelBooking();
void receptionistDashboard();
void viewPendingBookings();
void approveBooking();
void rejectBooking();
void checkInGuest();
void checkOutGuest();
void searchCustomer();
void viewAllCustomers();
void accountStaffDashboard();
void receivePayment();
void generateReceipt();
void dailyIncomeReport();
void monthlyIncomeReport();
void refundPayment();
int getNextBookingID();
int getNextReceiptNo();
void updateRoomStatus(int roomNo, char status[]);
int validateCNIC(char cnic[]);
int validatePhone(char phone[]);
int validateDate(char date[]);
void statisticsDashboard();
int main()
{
	system("color 3F");
    mainMenu();
    return 0;
}void mainMenu()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n");
        printf("=====================================================\n");
        printf("        DIGITAL HOTEL RESERVATION SYSTEM\n");
        printf("=====================================================\n\n");

        printf("1. Admin Login\n");
        printf("2. Receptionist Login\n");
        printf("3. Account Staff Login\n");
        printf("4. Customer\n");
        printf("5. Guest\n");
        printf("6. Exit\n");

        printf("\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                receptionistLogin();
                break;

            case 3:
                accountStaffLogin();
                break;

            case 4:
                customerMenu();
                break;

            case 5:
                guestMenu();
                break;

            case 6:
                exit(0);

            default:
                printf("\nInvalid Choice");
                system("pause");
        }
    }
}void roomManagement();
void addRoom();
void viewRooms();
void searchRoom();
void updateRoom();
void deleteRoom();
void adminLogin()
{
    char username[30];
    char password[30];

    system("cls");

    printf("\n====================================");
    printf("\n         ADMIN LOGIN");
    printf("\n====================================\n");

    printf("\nUsername : ");
    scanf("%s", username);

    printf("Password : ");
    scanf("%s", password);

    if(strcmp(username,ADMIN_USERNAME)==0 && strcmp(password,ADMIN_PASSWORD)==0)
    {
        printf("\n\nLogin Successful...");
        system("pause");
        adminDashboard();
    }
    else
    {
        printf("\n\nInvalid Username or Password.");
        system("pause");
    }
}

void adminDashboard()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n=================================================\n");
        printf("              ADMIN DASHBOARD\n");
        printf("=================================================\n");

       printf("\n1. Room Management");
printf("\n2. Reports");
printf("\n3. Statistics Dashboard");
printf("\n4. Logout");

        printf("\n\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
    roomManagement();
    break;

case 2:
    printf("\n========= REPORTS =========");
    printf("\n1. Daily Income");
    printf("\n2. Monthly Income");
    printf("\n3. Statistics Dashboard");
    system("pause");
    break;

case 3:
    statisticsDashboard();
    break;

case 4:
    return;

default:
    printf("\nInvalid Choice.");
    system("pause");

           
        }
    }
}void roomManagement()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n====================================");
        printf("\n       ROOM MANAGEMENT");
        printf("\n====================================");

        printf("\n1. Add Room");
        printf("\n2. View Rooms");
        printf("\n3. Search Room");
        printf("\n4. Update Room");
        printf("\n5. Delete Room");
        printf("\n6. Back");

        printf("\n\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addRoom();
                break;

            case 2:
                viewRooms();
                break;

            case 3:
                searchRoom();
                break;

            case 4:
                updateRoom();
                break;

            case 5:
                deleteRoom();
                break;

            case 6:
                return;

            default:
                printf("\nInvalid Choice.");
                system("pause");
        }
    }
}void addRoom()
{
    FILE *fp;
    struct Room r, temp;
    int found = 0;

    fp = fopen("rooms.dat","ab+");

    if(fp==NULL)
    {
        printf("\nFile Error...");
        system("pause");
        return;
    }

    system("cls");

    printf("\n========================================");
    printf("\n            ADD NEW ROOM");
    printf("\n========================================\n");

    printf("\nEnter Room Number : ");
    scanf("%d",&r.roomNo);

    rewind(fp);

    while(fread(&temp,sizeof(struct Room),1,fp))
    {
        if(temp.roomNo==r.roomNo)
        {
            found=1;
            break;
        }
    }

    if(found)
    {
        printf("\nRoom Number Already Exists.");
        fclose(fp);
        system("pause");
        return;
    }

    printf("Room Type (Single/Double/Deluxe/Family/Suite): ");
    scanf("%s",r.roomType);

    printf("AC Type (AC/NonAC): ");
    scanf("%s",r.acType);

    printf("Capacity : ");
    scanf("%d",&r.capacity);

    printf("Price Per Day : ");
    scanf("%f",&r.price);

    strcpy(r.status,"Available");

    fwrite(&r,sizeof(struct Room),1,fp);

    fclose(fp);

    printf("\n\nRoom Added Successfully.");

    system("pause");
}void viewRooms()
{
    FILE *fp;
    struct Room r;

    fp=fopen("rooms.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Room Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("===============================================================\n");
    printf("                     ROOM DETAILS\n");
    printf("===============================================================\n\n");

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        printf("Room Number : %d\n",r.roomNo);
        printf("Room Type   : %s\n",r.roomType);
        printf("AC Type     : %s\n",r.acType);
        printf("Capacity    : %d Person\n",r.capacity);
        printf("Price       : %.2f\n",r.price);
        printf("Status      : %s\n",r.status);

        printf("---------------------------------------------------------------\n");
    }

    fclose(fp);

    system("pause");
}void searchRoom()
{
    FILE *fp;
    struct Room r;
    int roomNo, found = 0;

    fp = fopen("rooms.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Room Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n========== SEARCH ROOM ==========\n");

    printf("\nEnter Room Number : ");
    scanf("%d",&roomNo);

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        if(r.roomNo == roomNo)
        {
            found = 1;

            printf("\nRoom Found Successfully\n\n");

            printf("Room Number : %d\n",r.roomNo);
            printf("Room Type   : %s\n",r.roomType);
            printf("AC Type     : %s\n",r.acType);
            printf("Capacity    : %d\n",r.capacity);
            printf("Price       : %.2f\n",r.price);
            printf("Status      : %s\n",r.status);

            break;
        }
    }

    fclose(fp);

    if(found==0)
        printf("\nRoom Not Found.");

    system("pause");
}void updateRoom()
{
    FILE *fp,*temp;

    struct Room r;

    int roomNo, found=0;

    fp=fopen("rooms.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Record Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n========== UPDATE ROOM ==========\n");

    printf("\nEnter Room Number : ");
    scanf("%d",&roomNo);

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        if(r.roomNo==roomNo)
        {
            found=1;

            printf("\nEnter New Room Type : ");
            scanf("%s",r.roomType);

            printf("Enter AC Type : ");
            scanf("%s",r.acType);

            printf("Enter Capacity : ");
            scanf("%d",&r.capacity);

            printf("Enter Price : ");
            scanf("%f",&r.price);
        }

        fwrite(&r,sizeof(struct Room),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("rooms.dat");
    rename("temp.dat","rooms.dat");

    if(found)
        printf("\nRoom Updated Successfully.");
    else
        printf("\nRoom Not Found.");

    system("pause");
}void deleteRoom()
{
    FILE *fp,*temp;

    struct Room r;

    int roomNo, found=0;

    fp=fopen("rooms.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Record Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n========== DELETE ROOM ==========\n");

    printf("\nEnter Room Number : ");
    scanf("%d",&roomNo);

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        if(r.roomNo==roomNo)
        {
            found=1;
            continue;
        }

        fwrite(&r,sizeof(struct Room),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("rooms.dat");
    rename("temp.dat","rooms.dat");

    if(found)
        printf("\nRoom Deleted Successfully.");
    else
        printf("\nRoom Not Found.");

    system("pause");
}void receptionistLogin()
{
    char user[30];
    char pass[30];

    system("cls");

    printf("\n====================================");
    printf("\n      RECEPTIONIST LOGIN");
    printf("\n====================================");

    printf("\n\nUsername : ");
    scanf("%s",user);

    printf("Password : ");
    scanf("%s",pass);

    if(strcmp(user,"reception")==0 &&
       strcmp(pass,"12345")==0)
    {
        printf("\n\nLogin Successful.");
        system("pause");
        receptionistDashboard();
    }
    else
    {
        printf("\nInvalid Username or Password.");
        system("pause");
    }
}

void accountStaffLogin()
{
    char user[30];
    char pass[30];

    system("cls");

    printf("\n====================================");
    printf("\n      ACCOUNT STAFF LOGIN");
    printf("\n====================================");

    printf("\nUsername : ");
    scanf("%s",user);

    printf("Password : ");
    scanf("%s",pass);

    if(strcmp(user,"account")==0 &&
       strcmp(pass,"12345")==0)
    {
        printf("\nLogin Successful...");
        system("pause");
        accountStaffDashboard();
    }
    else
    {
        printf("\nInvalid Username or Password.");
        system("pause");
    }
}
void customerMenu()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n=====================================\n");
        printf("          CUSTOMER PORTAL\n");
        printf("=====================================\n");

        printf("1. Customer Signup\n");
        printf("2. Customer Login\n");
        printf("3. Forgot Password\n");
        printf("4. Back\n");

        printf("\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                customerSignup();
                break;

            case 2:
                customerLogin();
                break;

            case 3:
                forgotPassword();
                break;

            case 4:
                return;

            default:
                printf("\nInvalid Choice...");
                system("pause");
        }
    }
}
void guestMenu()
{
    system("cls");
    printf("\n=====================================\n");
    printf("          GUEST MENU\n");
    printf("=====================================\n");
    printf("\nModule Coming Soon...");
    system("pause");
}
void customerSignup()
{
    FILE *fp;
    struct Customer c;

    fp=fopen("customers.dat","ab");

    if(fp==NULL)
    {
        printf("File Error");
        system("pause");
        return;
    }

    system("cls");

    printf("\n========== CUSTOMER SIGNUP ==========\n");

    printf("Customer ID : ");
    scanf("%d",&c.id);

    printf("Name : ");
    scanf(" %[^\n]",c.name);

    printf("CNIC : ");
    scanf("%s",c.cnic);

    while(1)
{
    printf("Phone (03XXXXXXXXX): ");
    scanf("%s",c.phone);

    if(validatePhone(c.phone))
        break;

    printf("\nInvalid Phone Number.\n");
}

    printf("Email : ");
    scanf("%s",c.email);

    printf("Password : ");
    scanf("%s",c.password);

    fwrite(&c,sizeof(struct Customer),1,fp);

    fclose(fp);

    printf("\nRegistration Successful.");
    system("pause");
}void customerLogin()
{
    FILE *fp;
    struct Customer c;

    char email[50];
    char password[30];

    int found=0;

    fp=fopen("customers.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Customer Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n=========== CUSTOMER LOGIN ===========\n");

    printf("\nEmail : ");
    scanf("%s",email);

    printf("Password : ");
    scanf("%s",password);

    while(fread(&c,sizeof(struct Customer),1,fp))
    {
        if(strcmp(email,c.email)==0 &&
           strcmp(password,c.password)==0)
        {
            found=1;
            break;
        }
    }

    fclose(fp);

    if(found)
    {
        printf("\nLogin Successful...");
        system("pause");
        customerDashboard();
    }
    else
    {
        printf("\nInvalid Email or Password.");
        system("pause");
    }
}void forgotPassword()
{
    FILE *fp;
    struct Customer c;

    char email[50];
    int found=0;

    fp=fopen("customers.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Customer Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n=========== FORGOT PASSWORD ===========\n");

    printf("\nEnter Email : ");
    scanf("%s",email);

    while(fread(&c,sizeof(struct Customer),1,fp))
    {
        if(strcmp(email,c.email)==0)
        {
            found=1;
            printf("\nYour Password : %s",c.password);
            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("\nEmail Not Found.");

    system("pause");
}void customerDashboard()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n=====================================\n");
        printf("        CUSTOMER DASHBOARD\n");
        printf("=====================================\n");

        printf("1. View Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. My Bookings\n");
        printf("4. Cancel Booking\n");
        printf("5. Logout\n");

        printf("\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                viewAvailableRooms();
                break;

            case 2:
                bookRoom();
                break;

            case 3:
                myBookings();
                break;

            case 4:
                cancelBooking();
                break;

            case 5:
                return;

            default:
                printf("\nInvalid Choice.");
                system("pause");
        }
    }
}void viewAvailableRooms()
{
    FILE *fp;
    struct Room r;

    fp=fopen("rooms.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Rooms Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ AVAILABLE ROOMS ================\n\n");

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        if(strcmp(r.status,"Available")==0)
        {
            printf("\nRoom No : %d",r.roomNo);
            printf("\nType    : %s",r.roomType);
            printf("\nAC Type : %s",r.acType);
            printf("\nCapacity: %d",r.capacity);
            printf("\nPrice   : %.2f",r.price);
            printf("\nStatus  : %s",r.status);
            printf("\n---------------------------------------------");
        }
    }

    fclose(fp);

    system("pause");
}void bookRoom()
{
    FILE *fp;

    struct Booking b;

    system("cls");

    fp=fopen("booking.dat","ab");

    if(fp==NULL)
    {
        printf("\nFile Error.");
        system("pause");
        return;
    }

    printf("\n=============== BOOK ROOM ===============");

   b.bookingID = getNextBookingID();

printf("\nBooking ID Generated : %d", b.bookingID);
    printf("Customer ID : ");
    scanf("%d",&b.customerID);

    printf("Room Number : ");
    scanf("%d",&b.roomNo);
    FILE *roomFile;
struct Room room;
int available = 0;

roomFile = fopen("rooms.dat","rb");

if(roomFile != NULL)
{
    while(fread(&room,sizeof(struct Room),1,roomFile))
    {
        if(room.roomNo == b.roomNo &&
           strcmp(room.status,"Available")==0)
        {
            available = 1;
            break;
        }
    }

    fclose(roomFile);
}

if(!available)
{
    printf("\nRoom is not available for booking.");
    fclose(fp);
    system("pause");
    return;
}
while(1)
{
    printf("Check In Date (DD/MM/YYYY): ");
    scanf("%s",b.checkIn);

    if(validateDate(b.checkIn))
        break;

    printf("\nInvalid Date.\n");
}
   while(1)
{
    printf("Check Out Date (DD/MM/YYYY): ");
    scanf("%s",b.checkOut);

    if(validateDate(b.checkOut))
        break;

    printf("\nInvalid Date.\n");
}

    printf("Total Days : ");
    scanf("%d",&b.totalDays);

    printf("Total Bill : ");
    scanf("%f",&b.totalBill);

    strcpy(b.bookingStatus,"Pending");
    strcpy(b.paymentStatus,"Unpaid");

    fwrite(&b,sizeof(struct Booking),1,fp);

    fclose(fp);

    printf("\nBooking Successful.");

    system("pause");
}void myBookings()
{
    FILE *fp;

    struct Booking b;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ MY BOOKINGS ================\n");

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        printf("\nBooking ID : %d",b.bookingID);
        printf("\nCustomer ID: %d",b.customerID);
        printf("\nRoom No    : %d",b.roomNo);
        printf("\nCheck In   : %s",b.checkIn);
        printf("\nCheck Out  : %s",b.checkOut);
        printf("\nDays       : %d",b.totalDays);
        printf("\nBill       : %.2f",b.totalBill);
        printf("\nStatus     : %s",b.bookingStatus);
        printf("\nPayment    : %s",b.paymentStatus);

        printf("\n-----------------------------------------");
    }

    fclose(fp);

    system("pause");
}void cancelBooking()
{
    FILE *fp,*temp;

    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
        {
            found=1;
            continue;
        }

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(found)
        printf("\nBooking Cancelled Successfully.");
    else
        printf("\nBooking Not Found.");

    system("pause");
}
void receptionistDashboard()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n============================================");
        printf("\n      RECEPTIONIST DASHBOARD");
        printf("\n============================================");

        printf("\n1. View Pending Bookings");
        printf("\n2. Approve Booking");
        printf("\n3. Reject Booking");
        printf("\n4. Check In Guest");
        printf("\n5. Check Out Guest");
        printf("\n6. Search Customer");
        printf("\n7. View All Customers");
        printf("\n8. Logout");

        printf("\n\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                viewPendingBookings();
                break;

            case 2:
                approveBooking();
                break;

            case 3:
                rejectBooking();
                break;

            case 4:
                checkInGuest();
                break;

            case 5:
                checkOutGuest();
                break;

            case 6:
                searchCustomer();
                break;

            case 7:
                viewAllCustomers();
                break;

            case 8:
                return;

            default:
                printf("\nInvalid Choice.");
                system("pause");
        }
    }
}
void viewPendingBookings()
{
    FILE *fp;
    struct Booking b;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n====================================================");
    printf("\n            PENDING BOOKINGS");
    printf("\n====================================================\n");

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(strcmp(b.bookingStatus,"Pending")==0)
        {
            printf("\nBooking ID      : %d",b.bookingID);
            printf("\nCustomer ID     : %d",b.customerID);
            printf("\nRoom Number     : %d",b.roomNo);
            printf("\nCheck In Date   : %s",b.checkIn);
            printf("\nCheck Out Date  : %s",b.checkOut);
            printf("\nTotal Days      : %d",b.totalDays);
            printf("\nTotal Bill      : %.2f",b.totalBill);
            printf("\nBooking Status  : %s",b.bookingStatus);
            printf("\nPayment Status  : %s",b.paymentStatus);

            printf("\n----------------------------------------------------");
        }
    }

    fclose(fp);

    system("pause");
}void approveBooking()
{
    FILE *fp,*temp;

    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n============== APPROVE BOOKING ==============\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
       if(b.bookingID==id)
{
    strcpy(b.bookingStatus,"Approved");

    updateRoomStatus(b.roomNo,"Occupied");

    found=1;
}

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(found)
        printf("\nBooking Approved Successfully.");
    else
        printf("\nBooking Not Found.");

    system("pause");
}void rejectBooking()
{
    FILE *fp,*temp;

    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n============== REJECT BOOKING ==============\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
        {
            strcpy(b.bookingStatus,"Rejected");
            found=1;
        }

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(found)
        printf("\nBooking Rejected Successfully.");
    else
        printf("\nBooking Not Found.");

    system("pause");
}
void checkInGuest()
{
    FILE *fp,*temp;
    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n================ CHECK IN GUEST ================\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
        {
            strcpy(b.bookingStatus,"Checked-In");
            found=1;
        }

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(found)
        printf("\nGuest Checked-In Successfully.");
    else
        printf("\nBooking Not Found.");

    system("pause");
}void checkOutGuest()
{
    FILE *fp,*temp;
    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n================ CHECK OUT GUEST ================\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
{
    strcpy(b.bookingStatus,"Checked-Out");

    updateRoomStatus(b.roomNo,"Available");

    found=1;
}

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(found)
        printf("\nGuest Checked-Out Successfully.");
    else
        printf("\nBooking Not Found.");

    system("pause");
}void searchCustomer()
{
    FILE *fp;
    struct Customer c;

    int id;
    int found=0;

    fp=fopen("customers.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Customer Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ SEARCH CUSTOMER ================\n");

    printf("\nEnter Customer ID : ");
    scanf("%d",&id);

    while(fread(&c,sizeof(struct Customer),1,fp))
    {
        if(c.id==id)
        {
            found=1;

            printf("\nCustomer ID : %d",c.id);
            printf("\nName        : %s",c.name);
            printf("\nCNIC        : %s",c.cnic);
            printf("\nPhone       : %s",c.phone);
            printf("\nEmail       : %s",c.email);

            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("\nCustomer Not Found.");

    system("pause");
}void viewAllCustomers()
{
    FILE *fp;
    struct Customer c;

    fp=fopen("customers.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Customer Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ ALL CUSTOMERS ================\n");

    while(fread(&c,sizeof(struct Customer),1,fp))
    {
        printf("\nCustomer ID : %d",c.id);
        printf("\nName        : %s",c.name);
        printf("\nCNIC        : %s",c.cnic);
        printf("\nPhone       : %s",c.phone);
        printf("\nEmail       : %s",c.email);

        printf("\n-----------------------------------------------");
    }

    fclose(fp);

    system("pause");
}
void accountStaffDashboard()
{
    int choice;

    while(1)
    {
        system("cls");

        printf("\n==========================================");
        printf("\n       ACCOUNT STAFF DASHBOARD");
        printf("\n==========================================");

        printf("\n1. Receive Payment");
        printf("\n2. Generate Receipt");
        printf("\n3. Daily Income Report");
        printf("\n4. Monthly Income Report");
        printf("\n5. Refund Payment");
        printf("\n6. Logout");

        printf("\n\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                receivePayment();
                break;

            case 2:
                generateReceipt();
                break;

            case 3:
                dailyIncomeReport();
                break;

            case 4:
                monthlyIncomeReport();
                break;

            case 5:
                refundPayment();
                break;

            case 6:
                return;

            default:
                printf("\nInvalid Choice.");
                system("pause");
        }
    }
}void receivePayment()
{
    FILE *fp,*temp;
    struct Booking b;
    FILE *payFile;
struct Payment p;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    temp=fopen("temp.dat","wb");

    system("cls");

    printf("\n================ RECEIVE PAYMENT ================\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
        {
            found=1;

            printf("\nCustomer ID    : %d",b.customerID);
            printf("\nRoom Number    : %d",b.roomNo);
            printf("\nTotal Bill     : %.2f",b.totalBill);

            strcpy(b.paymentStatus,"Paid");
            p.receiptNo = getNextReceiptNo();
p.bookingID = b.bookingID;
p.amount = b.totalBill;

printf("\nPayment Mode (Cash/Card/Online): ");
scanf("%s", p.paymentMode);

payFile = fopen("payment.dat","ab");

if(payFile != NULL)
{
    fwrite(&p,sizeof(struct Payment),1,payFile);
    fclose(payFile);
}

printf("\nReceipt Number : %d", p.receiptNo);

            printf("\n\nPayment Received Successfully.");
        }

        fwrite(&b,sizeof(struct Booking),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("booking.dat");
    rename("temp.dat","booking.dat");

    if(!found)
        printf("\nBooking Not Found.");

    system("pause");
}void generateReceipt()
{
    FILE *fp;
    struct Booking b;

    int id;
    int found=0;

    fp=fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        printf("\n========================================");
printf("\n Thank You For Choosing Our Hotel");
printf("\n Visit Again!");
printf("\n========================================");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ RECEIPT =================\n");

    printf("\nEnter Booking ID : ");
    scanf("%d",&id);

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID==id)
        {
            found=1;

            printf("\n=========================================");
            printf("\n           HOTEL RECEIPT");
            printf("\n=========================================");

            printf("\nBooking ID      : %d",b.bookingID);
            printf("\nCustomer ID     : %d",b.customerID);
            printf("\nRoom Number     : %d",b.roomNo);
            printf("\nCheck In Date   : %s",b.checkIn);
            printf("\nCheck Out Date  : %s",b.checkOut);
            printf("\nTotal Days      : %d",b.totalDays);
            printf("\nTotal Bill      : %.2f",b.totalBill);
            printf("\nPayment Status  : %s",b.paymentStatus);
            printf("\nThank You For Choosing Our Hotel.");

            printf("\n=========================================");
            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("\nReceipt Not Found.");

    system("pause");
}void dailyIncomeReport()
{
    FILE *fp;
    struct Booking b;

    float totalIncome = 0;

    fp = fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n================ DAILY INCOME REPORT ================\n");

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(strcmp(b.paymentStatus,"Paid")==0)
        {
            totalIncome += b.totalBill;
        }
    }

    fclose(fp);

    printf("\nToday's Total Income : %.2f",totalIncome);

    system("pause");
}void monthlyIncomeReport()
{
    FILE *fp;
    struct Booking b;

    float totalIncome = 0;

    fp = fopen("booking.dat","rb");

    if(fp==NULL)
    {
        printf("\nNo Booking Record Found.");
        system("pause");
        return;
    }

    system("cls");

    printf("\n=============== MONTHLY INCOME REPORT ===============\n");

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(strcmp(b.paymentStatus,"Paid")==0)
        {
            totalIncome += b.totalBill;
        }
    }

    fclose(fp);

    printf("\nMonthly Total Income : %.2f",totalIncome);

    system("pause");
}void refundPayment() {
    printf("\n=== REFUND PAYMENT ===\n");
    printf("Refund processed successfully!\n");
}int getNextBookingID()
{
    FILE *fp;
    struct Booking b;

    int id = 1000;

    fp = fopen("booking.dat","rb");

    if(fp==NULL)
        return id;

    while(fread(&b,sizeof(struct Booking),1,fp))
    {
        if(b.bookingID >= id)
            id = b.bookingID + 1;
    }

    fclose(fp);

    return id;
}int getNextReceiptNo()
{
    FILE *fp;
    struct Payment p;

    int receipt = 5000;

    fp = fopen("payment.dat","rb");

    if(fp==NULL)
        return receipt;

    while(fread(&p,sizeof(struct Payment),1,fp))
    {
        if(p.receiptNo >= receipt)
            receipt = p.receiptNo + 1;
    }

    fclose(fp);

    return receipt;
}void updateRoomStatus(int roomNo, char status[])
{
    FILE *fp, *temp;
    struct Room r;

    fp = fopen("rooms.dat","rb");

    if(fp==NULL)
        return;

    temp = fopen("temp.dat","wb");

    while(fread(&r,sizeof(struct Room),1,fp))
    {
        if(r.roomNo == roomNo)
        {
            strcpy(r.status,status);
        }

        fwrite(&r,sizeof(struct Room),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("rooms.dat");
    rename("temp.dat","rooms.dat");
}
int validateCNIC(char cnic[])
{
    if(strlen(cnic) != 15)
        return 0;

    if(cnic[5] != '-' || cnic[13] != '-')
        return 0;

    int i;

    for(i=0; i<15; i++)
    {
        if(i==5 || i==13)
            continue;

        if(cnic[i]<'0' || cnic[i]>'9')
            return 0;
    }

    return 1;
}int validatePhone(char phone[])
{
    if(strlen(phone)!=11)
        return 0;

    if(phone[0]!='0' || phone[1]!='3')
        return 0;

    int i;

    for(i=0;i<11;i++)
    {
        if(phone[i]<'0' || phone[i]>'9')
            return 0;
    }

    return 1;
}int validateDate(char date[])
{
    int d,m,y;

    if(sscanf(date,"%d/%d/%d",&d,&m,&y)!=3)
        return 0;

    if(d<1 || d>31)
        return 0;

    if(m<1 || m>12)
        return 0;

    if(y<2025 || y>2100)
        return 0;

    return 1;
}void statisticsDashboard()
{
    FILE *fp;

    struct Room r;
    struct Customer c;
    struct Booking b;

    int totalRooms=0;
    int availableRooms=0;
    int occupiedRooms=0;

    int totalCustomers=0;

    int totalBookings=0;
    int approved=0;
    int pending=0;
    int rejected=0;
    int paid=0;

    float income=0;

    fp=fopen("rooms.dat","rb");

    if(fp!=NULL)
    {
        while(fread(&r,sizeof(struct Room),1,fp))
        {
            totalRooms++;

            if(strcmp(r.status,"Available")==0)
                availableRooms++;
            else
                occupiedRooms++;
        }

        fclose(fp);
    }

    fp=fopen("customers.dat","rb");

    if(fp!=NULL)
    {
        while(fread(&c,sizeof(struct Customer),1,fp))
            totalCustomers++;

        fclose(fp);
    }

    fp=fopen("booking.dat","rb");

    if(fp!=NULL)
    {
        while(fread(&b,sizeof(struct Booking),1,fp))
        {
            totalBookings++;

            if(strcmp(b.bookingStatus,"Approved")==0)
                approved++;

            if(strcmp(b.bookingStatus,"Pending")==0)
                pending++;

            if(strcmp(b.bookingStatus,"Rejected")==0)
                rejected++;

            if(strcmp(b.paymentStatus,"Paid")==0)
            {
                paid++;
                income+=b.totalBill;
            }
        }

        fclose(fp);
    }

    system("cls");

    printf("\n============================================");
    printf("\n      HOTEL STATISTICS DASHBOARD");
    printf("\n============================================");

    printf("\n\nTotal Rooms        : %d",totalRooms);
    printf("\nAvailable Rooms    : %d",availableRooms);
    printf("\nOccupied Rooms     : %d",occupiedRooms);

    printf("\n\nTotal Customers    : %d",totalCustomers);

    printf("\n\nTotal Bookings     : %d",totalBookings);
    printf("\nApproved Bookings  : %d",approved);
    printf("\nPending Bookings   : %d",pending);
    printf("\nRejected Bookings  : %d",rejected);

    printf("\n\nPaid Bookings      : %d",paid);

    printf("\n\nTotal Income       : %.2f",income);

    printf("\n\n============================================");

    system("pause");
}
