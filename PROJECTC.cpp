#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ROOMS 200
#define MAX_BOOKINGS 500
#define ROOM_ID_LEN 5       
#define NAME_LEN 50
#define PAGE_SIZE 10

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char roomId[ROOM_ID_LEN];
    int type;       // 1: don, 2: doi
    double price;
    int status;     // 0: trong, 1: dang o, 2: bao tri
} Room;

typedef struct {
    int bookId;
    char roomId[ROOM_ID_LEN];
    char customerName[NAME_LEN];
    int days;
    double totalCost;
    Date receivedDateRoom;
} Booking;


Room rooms[MAX_ROOMS];
int roomCount = 0;

Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

int nextBookId = 1;


void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[n-1] = '\0';
        n--;
    }
}

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trim_newline(buffer);
}

int readInt(const char *prompt, int *out) {
    char line[128];
    while (1) {
        if (prompt) printf("%s", prompt);
        readLine(line, sizeof(line));
        if (strlen(line) == 0) return 0;
        char *endptr;
        long v = strtol(line, &endptr, 10);
        if (endptr == line || *endptr != '\0') {
            printf("Gia tri khong hop le, vui long nhap lai.\n");
            continue;
        }
        *out = (int)v;
        return 1;
    }
}

int readDouble(const char *prompt, double *out) {
    char line[128];
    while (1) {
        if (prompt) printf("%s", prompt);
        readLine(line, sizeof(line));
        if (strlen(line) == 0) return 0;
        char *endptr;
        double v = strtod(line, &endptr);
        if (endptr == line || *endptr != '\0') {
            printf("Gia tri khong hop le, vui long nhap lai.\n");
            continue;
        }
        *out = v;
        return 1;
    }
}

int findRoomIndexById(const char *roomId) {
    for (int i = 0; i < roomCount; ++i) {
        if (strcmp(rooms[i].roomId, roomId) == 0) return i;
    }
    return -1;
}

int isRoomIdUnique(const char *roomId) {
    return findRoomIndexById(roomId) == -1;
}

int validRoomType(int t) {
    return t == 1 || t == 2;
}


void addRoom() {
    if (roomCount >= MAX_ROOMS) {
        printf("Danh sach phong da day. Khong the them.\n");
        return;
    }

    char tmp[64];
    printf("=== THEM PHONG MOI ===\n");

    while (1) {
        printf("Nhap roomId (toi da 4 ky tu, khong rong): ");
        readLine(tmp, sizeof(tmp));
        if (strlen(tmp) == 0) {
		printf("Loi: roomId khong duoc rong.\n"); continue; }
        if ((int)strlen(tmp) >= ROOM_ID_LEN) {
		printf("Loi: roomId qua dai.\n"); continue; }
        if (!isRoomIdUnique(tmp)) {
		printf("Loi: roomId da ton tai.\n"); continue; }
        break;
    }

    Room r;
    memset(&r, 0, sizeof(r));
    strncpy(r.roomId, tmp, ROOM_ID_LEN);
    r.roomId[ROOM_ID_LEN - 1] = '\0';

    while (1) {
        int t;
        if (!readInt("Nhap type (1: Don, 2: Doi): ", &t)) {
		printf("Loi: type bat buoc.\n"); continue; }
        if (!validRoomType(t)) {
		printf("Loi: type chi hop le 1 hoac 2.\n"); continue; }
        r.type = t; break;
    }

    while (1) {
        double p;
        if (!readDouble("Nhap price (>= 0): ", &p)) {
		printf("Loi: price bat buoc.\n"); continue; }
        if (p < 0) {
		printf("Loi: price phai >= 0.\n"); continue; }
        r.price = p; break;
    }

    r.status = 0; // trong
    rooms[roomCount++] = r;
    printf("Them phong thanh cong.\n");
}

void updateRoom() {
    char id[ROOM_ID_LEN];
    printf("=== CAP NHAT PHONG ===\n");
    printf("Nhap roomId can cap nhat: ");
    readLine(id, sizeof(id));
    if (strlen(id) == 0) {
	printf("Loi: roomId bat buoc.\n"); return; }
    int idx = findRoomIndexById(id);
    if (idx == -1) {
	printf("Loi: roomId khong ton tai.\n"); return; }

    printf("Thong tin hien tai: roomId=%s, type=%d, price=%.2f, status=%d\n",
           rooms[idx].roomId, rooms[idx].type, rooms[idx].price, rooms[idx].status);

    while (1) {
        int t;
        if (!readInt("Nhap type moi (1: Don, 2: Doi): ", &t)) {
		printf("Loi: phai nhap type.\n"); continue; }
        if (!validRoomType(t)) {
		printf("Loi: type chi hop le 1 hoac 2.\n"); continue; }
        rooms[idx].type = t; break;
    }

    while (1) {
        double p;
        if (!readDouble("Nhap price moi (>=0): ", &p)) {
		printf("Loi: phai nhap price.\n"); continue; }
        if (p < 0) {
		printf("Loi: price phai >=0.\n"); continue; }
        rooms[idx].price = p; break;
    }

    printf("Cap nhat thanh cong. Khong the sua roomId va status tai chuc nang nay.\n");
}

void lockRoomForMaintenance() {
    char id[ROOM_ID_LEN];
    printf("=== BAO TRI (KHOA) PHONG ===\n");
    printf("Nhap roomId can bao tri: ");
    readLine(id, sizeof(id));
    if (strlen(id) == 0) {
	printf("Loi: roomId bat buoc.\n"); return; }
    int idx = findRoomIndexById(id);
    if (idx == -1) {
	printf("Loi: roomId khong ton tai.\n"); return; }
    if (rooms[idx].status == 1) {
	printf("Loi: Phong dang o. Khong the dat BAO TRI.\n"); return; }
    rooms[idx].status = 2;
    printf("Dat trang thai BAO TRI thanh cong cho phong %s.\n", rooms[idx].roomId);
}

void listRoomsPaginated() {
    if (roomCount == 0) {
	printf("Khong co phong nao de hien thi.\n"); return; }
    int totalPages = (roomCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int page = 1;
    while (1) {
        printf("\n=== DANH SACH PHONG - TRANG %d/%d ===\n", page, totalPages);
        printf("No\tRoomId\tType\tPrice\tStatus\n");
        int start = (page - 1) * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > roomCount) end = roomCount;
        for (int i = start; i < end; ++i) {
            const char *st = rooms[i].status == 0 ? "TRONG" : rooms[i].status == 1 ? "DANG O" : "BAO TRI";
            printf("%d\t%s\t%d\t%.2f\t%s\n", i+1, rooms[i].roomId, rooms[i].type, rooms[i].price, st);
        }
        printf("\n(n) trang tiep, (p) trang truoc, (q) thoat: ");
        char cmd[8]; readLine(cmd, sizeof(cmd));
        if (strlen(cmd) == 0) continue;
        if (cmd[0]=='n'||cmd[0]=='N') { if (page<totalPages) page++;
		else
		printf("Day la trang cuoi.\n"); }
        else if (cmd[0]=='p'||cmd[0]=='P') { if (page>1) page--;
		else
		printf("Day la trang dau.\n"); }
        else if (cmd[0]=='q'||cmd[0]=='Q') break;
        else
		printf("Lenh khong hop le.\n");
    }
}

void searchAvailableByType() {
    printf("=== TIM PHONG TRONG THEO TYPE ===\n");
    int type;
    if (!readInt("Nhap type (1: Don, 2: Doi): ", &type)) {
	printf("Loi: phai nhap type.\n"); return; }
    if (!validRoomType(type)) {
	printf("Loi: type chi hop le 1 hoac 2.\n"); return; }
    int found = 0;
    printf("Phong trong, type=%d:\n", type);
    for (int i=0;i<roomCount;i++) {
        if (rooms[i].type==type && rooms[i].status==0) {
		printf(" - %s | price=%.2f\n", rooms[i].roomId, rooms[i].price); found=1; }
    }
    if (!found) printf("Khong tim thay phong phu hop.\n");
}

int cmpPriceDesc(const void *a, const void *b) {
    const Room *r1 = (const Room *)a;
    const Room *r2 = (const Room *)b;
    if (r1->price < r2->price) return 1;
    if (r1->price > r2->price) return -1;
    return 0;
}

void sortRoomsByPriceDesc() {
    if (roomCount <= 1) {
	printf("Khong can sap xep.\n"); return; }
    qsort(rooms, roomCount, sizeof(Room), cmpPriceDesc);
    printf("Sap xep phong theo price (giam dan) thanh cong.\n");
}

int validDate(int d,int m,int y) { return y>=1900 && m>=1 && m<=12 && d>=1 && d<=31; }

void checkIn() {
    char id[ROOM_ID_LEN];
    printf("=== CHECK-IN ===\nNhap roomId: ");
    readLine(id,sizeof(id));
    if (strlen(id)==0) {
	printf("Loi: roomId bat buoc.\n"); return; }
    int idx=findRoomIndexById(id);
    if (idx==-1) {
	printf("Loi: roomId khong ton tai.\n"); return; }
    if (rooms[idx].status!=0) {
	printf("Loi: Phong khong trong.\n"); return; }
    
    Booking b;
    b.bookId = nextBookId++;
    strncpy(b.roomId, rooms[idx].roomId, ROOM_ID_LEN);

    printf("Nhap ten khach hang: ");
    readLine(b.customerName,sizeof(b.customerName));
    if (strlen(b.customerName)==0) {
	printf("Loi: ten khach hang bat buoc.\n"); return; }

    if (!readInt("Nhap so ngay o (>0): ", &b.days) || b.days<=0) {
	printf("Loi: so ngay phai >0.\n"); return; }

    int d,m,y;
    if (!readInt("Nhap ngay nhan - ngay: ", &d) ||
        !readInt("Nhap ngay nhan - thang: ", &m) ||
        !readInt("Nhap ngay nhan - nam: ", &y) ||
        !validDate(d,m,y)) {
		printf("Loi: ngay thang nam khong hop le.\n"); return; }

    b.receivedDateRoom.day=d; b.receivedDateRoom.month=m; b.receivedDateRoom.year=y;
    b.totalCost = rooms[idx].price * b.days;

    rooms[idx].status=1;
    if (bookingCount>=MAX_BOOKINGS) {
	printf("Loi: khong the tao booking.\n"); rooms[idx].status=0; return; }
    bookings[bookingCount++] = b;
    printf("Check-in thanh cong. bookingId=%d, totalCost=%.2f\n", b.bookId, b.totalCost);
}

void showBookingHistory() {
    char id[ROOM_ID_LEN];
    printf("=== LICH SU THUE THEO ROOMID ===\nNhap roomId: ");
    readLine(id,sizeof(id));
    if (strlen(id)==0) {
	printf("Loi: roomId bat buoc.\n"); return; }
    int idx=findRoomIndexById(id);
    if (idx==-1) {
	printf("Loi: roomId khong ton tai.\n"); return; }

    int found=0;
    for (int i=0;i<bookingCount;i++) {
        if (strcmp(bookings[i].roomId,id)==0) {
            found=1;
            printf("\n--- Booking ID: %d ---\n", bookings[i].bookId);
            printf("Ten khach hang: %s\n", bookings[i].customerName);
            printf("So ngay: %d\n", bookings[i].days);
            printf("Tong tien: %.2f\n", bookings[i].totalCost);
            printf("Ngay nhan: %02d/%02d/%04d\n",
                   bookings[i].receivedDateRoom.day,
                   bookings[i].receivedDateRoom.month,
                   bookings[i].receivedDateRoom.year);
        }
    }
    if (!found) printf("Khong co lich su thue cho roomId %s\n", id);
}

void initSampleRooms() {
    Room sample[] = {
        {"101", 1, 500.0, 0},
        {"102", 2, 800.0, 0},
        {"103", 1, 450.0, 1},
        {"104", 2, 900.0, 0},
        {"105", 1, 550.0, 2},
        {"106", 2, 750.0, 0},
        {"107", 2, 850.0, 1}
    };
    int n = sizeof(sample)/sizeof(sample[0]);
    for(int i=0;i<n && roomCount<MAX_ROOMS;i++) rooms[roomCount++]=sample[i];
}

void initSampleBookings() {
    Booking b1 = {nextBookId++, "103", "Nguyen Van A", 3, 1350.0, {1,11,2025}};
    Booking b2 = {nextBookId++, "108", "Le Thi B", 2, 1700.0, {5,11,2025}};
    bookings[bookingCount++] = b1;
    bookings[bookingCount++] = b2;
}

void showMenu() {
    printf("\n================= MENU QUAN LY KHACH SAN =================\n");
    printf("||1. Them phong moi                                     ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||2. Cap nhat phong                                     ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||3. Bao tri phong (Khoa)                               ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||4. Hien thi danh sach phong (Co phan trang)           ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||5. Tim phong trong theo type                          ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||6. Sap xep phong theo price (Giam dan)                ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||7. Check-in (Tao booking)                             ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||8. Xem lich su thue theo roomId                       ||\n");
    printf("*----*---------------------------------------------------*\n");
    printf("||0. Thoat                                              ||\n");
    printf("==========================================================\n");
    printf("Nhap lua chon: ");
}

int main() {
    initSampleRooms();
    initSampleBookings();

    while(1) {
        showMenu();
        char line[32];
        readLine(line,sizeof(line));
        if (strlen(line)==0) { printf("Nhap lua chon hop le.\n"); continue; }
        int choice = atoi(line);
        switch(choice) {
            case 1: addRoom(); break;
            case 2: updateRoom(); break;
            case 3: lockRoomForMaintenance(); break;
            case 4: listRoomsPaginated(); break;
            case 5: searchAvailableByType(); break;
            case 6: sortRoomsByPriceDesc(); break;
            case 7: checkIn(); break;
            case 8: showBookingHistory(); break;
            case 0: printf("Dang thoat chuong trinh...\n"); return 0;
            default: printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
    }
    return 0;
}

