#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#define MAX_ITEMS 100
#define DISCOUNT_RATE 0.25
#define DISCOUNT_THRESHOLD 2000.000
#define MAX_TABLE 20
#define MAX_KHACHHANG 1000
typedef struct
{
    int ma_mon;
    char ten_mon[100];
    float gia_tien;
} MenuItem;
typedef struct
{
    char tentaikhoan[50];
    char matkhau[50];
    char tenNhanVien[50];
    int isAdmin;
} NhanVien;
typedef struct
{
    char hoten[100];
    char sdt[20];
} KhachHang;
typedef struct
{
    int x, y;
    int width;
    const char *label;
    void (*action)();
} Button;
struct DatBan {
    int ma_ban;
    char thoi_gian[100];
    char gio[10]; 
};
char tenNhanVienDangNhap[50] = "";
int needRedraw = 1;
int isLoggedIn = 0;
int isAdmin = 0; 
int asciiPrinted = 0;
CONSOLE_SCREEN_BUFFER_INFO csbi;
int consoleWidth;
int consoleHeight;
void gotoxy(short x, short y)
{
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void setConsoleBufferSize(int width, int height)
{
    COORD bufferSize = {width, height};
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE), bufferSize);
}
void hideCursor()
{
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}
void drawButton(Button btn)
{
    setColor(11);gotoxy(btn.x, btn.y);printf("╔");
    for (int i = 0; i < btn.width - 2; i++)
     printf("═");
    printf("╗");gotoxy(btn.x, btn.y + 1);printf("║");
    int padding = (btn.width - 2 - (int)strlen(btn.label)) / 2;
    for (int i = 0; i < padding; i++)
     printf(" ");
    setColor(14);printf("%s", btn.label);setColor(11);
    for (int i = 0; i < btn.width - 2 - padding - (int)strlen(btn.label); i++)
     printf(" ");
    setColor(11);printf("║");gotoxy(btn.x, btn.y + 2);printf("╚");
    for (int i = 0; i < btn.width - 2; i++)
        printf("═");
    printf("╝");
}
void PBL() {
    int startX = 30,startY = 5; setColor(11);
    for (int i = 0; i < 7; i++) printf("\n");  
    gotoxy(startX, startY + 0);
    printf("╔═══════════════════════════════════════════════════════════════════════╗");
    gotoxy(startX, startY + 1);
    printf("║");setColor(12);
    printf("                      THANKS FOR USING OUR PROGRAM                     ");
    setColor(11);printf("║");
    gotoxy(startX, startY + 2);printf("║");setColor(14);
    printf("                      DO AN LAP TRINH TINH TOAN PBL                    ");
    setColor(11); printf("║");
    gotoxy(startX, startY + 3);printf("║");setColor(14);
    printf("     TEN DE TAI: UNG DUNG DAT MON AN VA THANH TOAN DON HANG            ");
    setColor(11);printf("║");gotoxy(startX, startY + 4);
    printf("║");setColor(14);
    printf("                      SVTH: Nguyen Thanh Hang                          ");
    setColor(11); printf("║");gotoxy(startX, startY + 5);
    printf("║");setColor(14);
     printf("                            Le Hong Nhat Minh                          ");
    setColor(11);printf("║");gotoxy(startX, startY + 6);
    printf("║"); setColor(14);
    printf("                      GVHD: Nguyen Thi Minh Hy                         ");
    setColor(11);printf("║");gotoxy(startX, startY + 7);
    printf("╚═══════════════════════════════════════════════════════════════════════╝");
    setColor(7);
}
void exitProgram()
{
    system("cls"); setColor(11);Sleep(500);
    PBL();Sleep(1500);exit(0);
}
void generateID(char ID[])
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(ID, "%02d%02d%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}
char *Login()
{
    NhanVien danhsachnhanvien[5] = {
        {"tranleson", "27042006", "Tran Le Son", 1}, // Admin
        {"nguyenthanhhang", "29082006", "Nguyen Thanh Hang", 0},
        {"lehongnhatminh", "17092006", "Le Hong Nhat Minh", 0},
        {"phanlamnhu", "23112006", "Phan Lam Nhu", 0},
        {"buingocanh", "24042006", "Bui Ngoc Anh", 0}};
    static char tenNhanVien[50] = "";
    char tentaikhoan[50], matkhau[50],*temp = NULL;
    int boxX = 40,boxY = 8,boxWidth = 55,boxHeight = 7;
    while (1) {
        system("cls");setColor(11); gotoxy(boxX, boxY);printf("╔");
        for (int i = 0; i < boxWidth - 2; i++)
        printf("═");
        printf("╗");
        for (int i = 1; i < boxHeight - 1; i++) {
            gotoxy(boxX, boxY + i);printf("║");
            gotoxy(boxX + boxWidth - 1, boxY + i);printf("║"); }
        gotoxy(boxX, boxY + boxHeight - 1);printf("╚");
        for (int i = 0; i < boxWidth - 2; i++)
         printf("═");
        printf("╝");setColor(14);gotoxy(boxX + 2, boxY + 1);
        printf("Username : ");setColor(7);
        scanf("%49s", tentaikhoan);setColor(14);
        gotoxy(boxX + 2, boxY + 2);printf("Password : ");
        setColor(7);scanf("%49s", matkhau);
        for (int i = 0; i < 5; i++){
            if (strcmp(danhsachnhanvien[i].tentaikhoan, tentaikhoan) == 0 &&
                strcmp(danhsachnhanvien[i].matkhau, matkhau) == 0) {
                temp = danhsachnhanvien[i].tenNhanVien;
                strcpy(tenNhanVien, temp);
                isAdmin = danhsachnhanvien[i].isAdmin;
                gotoxy(boxX + 2, boxY + 4);setColor(10);
                printf("Dang nhap thanh cong! Xin chao %s", temp);
                if (isAdmin) {
                    gotoxy(boxX + 2, boxY + 5);
                    printf("Ban dang dang nhap voi quyen Admin");  }
                Sleep(1000);
                return tenNhanVien; } }
        gotoxy(boxX + 2, boxY + 4);setColor(12);
        printf("Sai tai khoan hoac mat khau. Thu lai...");
        Sleep(1200);}
    return tenNhanVien;
}
void loginAction()
{
    system("cls");setColor(11);
    char *tenDangNhap = Login();
    if (tenDangNhap == NULL || strlen(tenDangNhap) == 0) {
        printf("\n\t Đăng nhập thất bại.\n");
        system("pause");
        return; }
    strcpy(tenNhanVienDangNhap, tenDangNhap);
    isLoggedIn = 1;
    char ID[9];
    generateID(ID);system("cls");setColor(11);
    gotoxy(45, 10);
    printf("╔════════════════════════════════════╗");
    gotoxy(45, 11);
    printf("║                                    ║");
    gotoxy(45, 12);
    printf("╚════════════════════════════════════╝");
    setColor(14);gotoxy(47, 11);
    printf("Mã giao dịch hôm nay là: %s", ID);
    Sleep(2000);system("cls");
}
void RemoveSpace(char *str)
{
    while (strlen(str) > 0 && (str[strlen(str) - 1] == ' ' || str[strlen(str) - 1] == '\n' || str[strlen(str) - 1] == '\r')) {str[strlen(str) - 1] = '\0'; }
    int start = 0;
    while (str[start] == ' '){ start++;}
    if (start > 0) { memmove(str, str + start, strlen(str + start) + 1);}
}
void PrintMenu(MenuItem menu[], int *count)
{
    char line[250];
    FILE *f = fopen("food.txt", "r");
    if (f == NULL){
        printf("\033[31mKhông thể mở file!\033[0m\n");
        exit(1);}
    printf("\033[33m╔═════╦═════════════════════════════════╦════════════╗\033[0m\n");
    printf("\033[33m║\033[0m %-3s \033[33m║\033[0m %-33s \033[33m║\033[0m %-11s \033[33m║\033[0m\n", "Ma", "Tên Món", "Giá (VND)");
    printf("\033[33m╠═════╬═════════════════════════════════╬════════════╣\033[0m\n");
    while (fgets(line, sizeof(line), f) != NULL) {
        if (line[0] != '\n')  {
            if (sscanf(line, "%d %99[^0-9] %f", &menu[*count].ma_mon, menu[*count].ten_mon, &menu[*count].gia_tien) == 3) {
                printf("\033[33m║\033[0m %-3d \033[33m║\033[0m %-31s \033[33m║\033[0m %10.3f \033[33m║\033[0m\n",
                       menu[*count].ma_mon, menu[*count].ten_mon, menu[*count].gia_tien);
                (*count)++;
                if (*count >= MAX_ITEMS)
                    break;}
            else{
                printf("Lỗi đọc dòng: %s", line);}} }
    printf("\033[33m╚═════╩═════════════════════════════════╩════════════╝\033[0m\n");
    fclose(f);
}
void addMenuItem()
{
    system("cls");
    MenuItem newItem;
    FILE *f = fopen("food.txt", "r");
    int maxID = 0;
    char line[250];
    while (f && fgets(line, sizeof(line), f))  {
        int id;
        if (sscanf(line, "%d", &id) == 1 && id > maxID) {
            maxID = id; } }
    if (f)
     fclose(f);
    newItem.ma_mon = maxID + 1;
    setColor(11); gotoxy(40, 5);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 6);printf("║");setColor(14);
    printf("              THÊM MÓN MỚI                  ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf("  Mã món:     %-30d", newItem.ma_mon);
    setColor(11);printf("║");gotoxy(40, 9);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 10); printf("║");setColor(14);
    printf("  Nhập tên món:                             ");
    setColor(11);printf("║");gotoxy(40, 11);
    printf("║");setColor(15);
    printf("                                            ");
    setColor(11); printf("║");gotoxy(40, 12);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 13);printf("║");setColor(14);
    printf("  Nhập giá món (VND):                       ");
    setColor(11);printf("║");gotoxy(40, 14);
    printf("║");setColor(15);
    printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 15);
    printf("╚════════════════════════════════════════════╝");
    gotoxy(54, 11);setColor(15);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);;
    gets(newItem.ten_mon);
    RemoveSpace(newItem.ten_mon);
    gotoxy(62, 14);setColor(15);
    scanf("%f", &newItem.gia_tien);
    while (getchar() != '\n'); 
    setColor(11);gotoxy(40, 17);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 18);printf("║");setColor(14);
    printf("           THÔNG TIN MÓN MỚI                ");
    setColor(11);printf("║");gotoxy(40, 19);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 20);printf("║");setColor(14);
    printf("  Mã món      : %-28d", newItem.ma_mon);
    setColor(11);printf("║");gotoxy(40, 21);
    printf("║");setColor(14);
    printf("  Tên món     : %-28s", newItem.ten_mon);
    setColor(11);printf("║");
    gotoxy(40, 22);printf("║");setColor(14);
    printf("  Giá món     : %-28.3f", newItem.gia_tien);
    setColor(11);printf("║");gotoxy(40, 23);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 24);printf("║");setColor(14);
    printf("  Xác nhận thêm món? (Y/N):                 ");
    setColor(11);printf("║");gotoxy(40, 25);
    printf("╚════════════════════════════════════════════╝");
    gotoxy(70, 24);
    char confirm;
    scanf("%c", &confirm);
    while (getchar() != '\n');
    if (toupper(confirm) == 'Y') {
        f = fopen("food.txt", "a");
        if (!f){
            setColor(12);
            gotoxy(40, 27);
            printf("Không thể mở file để ghi!");
            Sleep(1500);
            return;
        }
        fprintf(f, "%-2d  %-25s %.3f\n", newItem.ma_mon, newItem.ten_mon, newItem.gia_tien);
        fclose(f);
        setColor(10);gotoxy(40, 27);
        printf("Thêm món thành công!"); }
    else{
        setColor(12);
        gotoxy(40, 27);
        printf("Đã hủy thêm món."); }
    Sleep(1500);
}
void deleteMenuItem()
{
    system("cls");
    MenuItem menu[MAX_ITEMS];
    int count = 0;
    setColor(11);
    printf("|||\\      ///|||   ||||||||||   |||\\    |||   |||      |||\n");
    printf("||| \\    /// |||   |||          ||| \\   |||   |||      |||\n");
    printf("|||  \\  ///  |||   ||||||||||   |||  \\  |||   |||      |||\n");
    printf("|||   \\///   |||   |||          |||   \\ |||   |||      |||\n");
    printf("|||          |||   ||||||||||   |||    \\|||   ||||||||||||\n");
    PrintMenu(menu, &count);
    while (getchar() != '\n');
    getchar();
    system("cls");setColor(11);gotoxy(40, 5);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 6);printf("║");setColor(14);
    printf("                XÓA MÓN ĂN                  ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf("  Nhập mã món cần xóa:                      ");
    setColor(11);printf("║");gotoxy(40, 9);
    printf("║");setColor(15);
    printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 10);
    printf("╚════════════════════════════════════════════╝");
    int ma_mon;
    gotoxy(64, count + 9);setColor(15);
    scanf("%d", &ma_mon);
    while (getchar() != '\n') ;
    int found = 0;
    char ten_mon[100];
    float gia_tien;
    FILE *f = fopen("food.txt", "r");
    if (!f) {
        setColor(12); gotoxy(40, count + 12);
        printf("Không thể mở file!");
        Sleep(1500);
        return;}
    char line[250];
    while (fgets(line, sizeof(line), f)){
        int id;
        char ten[100];
        float gia;
        if (sscanf(line, "%d %[^0-9] %f", &id, ten, &gia) == 3){
            if (id == ma_mon){
                found = 1;
                strcpy(ten_mon, ten);
                gia_tien = gia;
                break; }}}
    fclose(f);
    if (!found) {
        setColor(12);
        gotoxy(40, count + 12);
        printf("Không tìm thấy món có mã %d!", ma_mon);
        Sleep(1500);
        return; }
    RemoveSpace(ten_mon);setColor(11);gotoxy(40, 12);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 13);printf("║");setColor(14);
    printf("          THÔNG TIN MÓN CẦN XÓA             ");
    setColor(11);printf("║");gotoxy(40, 14);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 15);printf("║");setColor(14);
    printf("  Mã món      : %-28d", ma_mon);
    setColor(11);printf("║");gotoxy(40, 16);
    printf("║"); setColor(14);
    printf("  Tên món     : %-28s", ten_mon);
    setColor(11);printf("║");
    gotoxy(40, 17);printf("║");setColor(14);
    printf("  Giá món     : %-28.3f", gia_tien);
    setColor(11);printf("║");gotoxy(40, 18);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 19);printf("║");setColor(14);
    printf("  Xác nhận xóa món? (Y/N):                  ");
    setColor(11);printf("║");gotoxy(40, 20);
    printf("╚════════════════════════════════════════════╝");
    gotoxy(69, count + 19);
    char confirm;
    scanf("%c", &confirm);
    while (getchar() != '\n');
    if (toupper(confirm) != 'Y') {
        setColor(12);
        gotoxy(40, count + 22);
        printf("Đã hủy xóa món.");
        Sleep(1500);
        return;}
    f = fopen("food.txt", "r");
    FILE *temp = fopen("temp_food.txt", "w");
    if (!f || !temp){
        setColor(12);
        gotoxy(40, count + 22);
        printf("Không thể mở file!");
        Sleep(1500);
        if (f)
            fclose(f);
        if (temp)
            fclose(temp);
        return;}
    while (fgets(line, sizeof(line), f)) {
        int id;
        if (sscanf(line, "%d", &id) == 1){
            if (id != ma_mon){
                fputs(line, temp); }}
        else {
            fputs(line, temp); } }
    fclose(f);
    fclose(temp);
    if (remove("food.txt") != 0) {
        setColor(12); gotoxy(40, count + 22);
        printf("Không thể xóa file cũ!");
        Sleep(1500);
        return;}
    if (rename("temp_food.txt", "food.txt") != 0){
        setColor(12); gotoxy(40, count + 22);
        printf("Không thể đổi tên file tạm!");
        Sleep(1500);
        return;}
    setColor(10);gotoxy(40, count + 22);
    printf("Xóa món thành công!");
    Sleep(1500);
}
void updateMenuItem()
{
    system("cls");
    MenuItem menu[MAX_ITEMS];
    int count = 0;setColor(11);
    printf("|||\\      ///|||   ||||||||||   |||\\    |||   |||      |||\n");
    printf("||| \\    /// |||   |||          ||| \\   |||   |||      |||\n");
    printf("|||  \\  ///  |||   ||||||||||   |||  \\  |||   |||      |||\n");
    printf("|||   \\///   |||   |||          |||   \\ |||   |||      |||\n");
    printf("|||          |||   ||||||||||   |||    \\|||   ||||||||||||\n");
    PrintMenu(menu, &count);
    while (getchar() != '\n');
    getchar();
    system("cls");setColor(11);gotoxy(40, 5);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 6);printf("║");setColor(14);
    printf("            CẬP NHẬT MÓN ĂN                 ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf("  Nhập mã món cần cập nhật:                 ");
    setColor(11);printf("║");gotoxy(40, 9);
    printf("║");setColor(15);
    printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 10);
    printf("╚════════════════════════════════════════════╝");
    int ma_mon;
    gotoxy(69, count + 9);setColor(15);
    scanf("%d", &ma_mon);
    while (getchar() != '\n') ;
    char current_name[100] = "";
    float current_price = 0;
    int found = 0;
    FILE *f = fopen("food.txt", "r");
    if (!f){
        setColor(12); gotoxy(40, count + 12);
        printf("Không thể mở file!");
        Sleep(1500);
        return;}
    char line[250];
    while (fgets(line, sizeof(line), f)){
        int id;
        char ten[100];
        float gia;
        if (sscanf(line, "%d %[^0-9] %f", &id, ten, &gia) == 3){
            if (id == ma_mon){
                found = 1;
                strcpy(current_name, ten);
                current_price = gia;
                break; }}}
    fclose(f);
    if (!found) {
        setColor(12);gotoxy(40, count + 12);
        printf("Không tìm thấy món có mã %d!", ma_mon);
        Sleep(1500);
        return; }
    RemoveSpace(current_name);
    system("cls");setColor(11);gotoxy(40, 5);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 6);printf("║");setColor(14);
    printf("            THÔNG TIN HIỆN TẠI              ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf("  Mã món      : %-28d", ma_mon);
    setColor(11);printf("║");gotoxy(40, 9);
    printf("║");setColor(14);
    printf("  Tên món     : %-28s", current_name);
    setColor(11);printf("║");
    gotoxy(40, 10);printf("║"); setColor(14);
    printf("  Giá món     : %-28.3f", current_price);
    setColor(11);printf("║");gotoxy(40, 11);
    printf("╚════════════════════════════════════════════╝");
    system("cls");setColor(11); gotoxy(40, 5);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 6);printf("║");setColor(14);
    printf("            NHẬP THÔNG TIN MỚI              ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf("  Mã mới (0 để giữ nguyên):                 ");
    setColor(11); printf("║");gotoxy(40, 9);
    printf("║");setColor(15);printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 10);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 11);printf("║");setColor(14);
    printf("  Tên mới (Enter để giữ nguyên):            ");
    setColor(11);printf("║");gotoxy(40, 12);printf("║");setColor(15);
    printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 13);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 14);printf("║");setColor(14);
    printf("  Giá mới (0 để giữ nguyên):                ");
    setColor(11); printf("║");gotoxy(40, 15);printf("║");
    setColor(15);
    printf("                                            ");
    setColor(11);printf("║");gotoxy(40, 16);
    printf("╚════════════════════════════════════════════╝");
    int newID;
    char newName[100];
    float newPrice;
    gotoxy(42, count + 24);
    setColor(15);
    scanf("%d", &newID);
    while (getchar() != '\n');
    if (newID == 0){
        newID = ma_mon;}
    else{
        int id_exists = 0;
        FILE *check = fopen("food.txt", "r");
        if (check) {
            while (fgets(line, sizeof(line), check))   {
                int id;
                char ten[100];
                float gia;
                if (sscanf(line, "%d %[^0-9] %f", &id, ten, &gia) == 3) {
                    if (id == newID && id != ma_mon) {
                        id_exists = 1;
                        break;}}}
            fclose(check);}
        if (id_exists){
            setColor(12);gotoxy(40, count + 33);
            printf("Mã món %d đã tồn tại! Sử dụng mã cũ %d.", newID, ma_mon);
            Sleep(1500);newID = ma_mon; } }
    gotoxy(42, count + 27);setColor(15);gets(newName);
    if (strlen(newName) == 0) {
        strcpy(newName, current_name);}
    else{
        RemoveSpace(newName); }
    gotoxy(42, count + 30);setColor(15);scanf("%f", &newPrice);
    while (getchar() != '\n');
    if (newPrice == 0){
        newPrice = current_price;}
    setColor(11);gotoxy(40, 18);
    printf("╔════════════════════════════════════════════╗");
    gotoxy(40, 19);printf("║");setColor(14);
    printf("        THÔNG TIN SAU KHI CẬP NHẬT          ");
    setColor(11);printf("║");gotoxy(40, 20);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 21);printf("║");setColor(14);
    printf("  Mã món      : %-28d", newID);
    setColor(11);printf("║");gotoxy(40, 22);printf("║");setColor(14);
    printf("  Tên món     : %-28s", newName);
    setColor(11);printf("║");gotoxy(40, 23);printf("║");
    setColor(14); printf("  Giá món     : %-28.3f", newPrice);
    setColor(11); printf("║");gotoxy(40, 24);
    printf("╠════════════════════════════════════════════╣");
    gotoxy(40, 25);printf("║");setColor(14);
    printf("  Xác nhận cập nhật? (Y/N):                 ");
    setColor(11);printf("║");gotoxy(40, 26);
    printf("╚════════════════════════════════════════════╝");
    gotoxy(69, count + 40);
    char confirm;
    scanf("%c", &confirm);
    while (getchar() != '\n') ;
     if (toupper(confirm) != 'Y') {
        setColor(12);  gotoxy(40, count + 43);
        printf("Đã hủy cập nhật.");
        Sleep(1500);
        return; }
    f = fopen("food.txt", "r");
    FILE *temp = fopen("temp_food.txt", "w");
    if (!f || !temp) {
        setColor(12);gotoxy(40, count + 43);
        printf("Không thể mở file!");
        Sleep(1500);
        if (f)     fclose(f);
        if (temp)    fclose(temp);
        return;}
    while (fgets(line, sizeof(line), f)) {
        int id;
        char ten[100];
        float gia;
        if (sscanf(line, "%d %[^0-9] %f", &id, ten, &gia) == 3) {
            if (id == ma_mon)    {
                fprintf(temp, "%-2d  %-25s %.3f\n", newID, newName, newPrice);  }
            else  {
                fputs(line, temp);  } }
        else{
            fputs(line, temp);  }}
    fclose(f);
    fclose(temp);
    if (remove("food.txt") != 0)  {
        setColor(12); gotoxy(40, count + 43);
        printf("Không thể xóa file cũ!");
        Sleep(1500);
        return; }
    if (rename("temp_food.txt", "food.txt") != 0) {
        setColor(12); gotoxy(40, count + 43);
        printf("Không thể đổi tên file tạm!");Sleep(1500);
        return; }
    setColor(10); gotoxy(40, count + 43);
    printf("Cập nhật thành công!");Sleep(1500);
}
void menuManagement()
{
    int lua_chon;
    while (1) {
        system("cls");setColor(11);gotoxy(40, 5);
        setColor(11);gotoxy(40, 5);
        printf("╔════════════════════════════════════════════╗");
        gotoxy(40, 6);printf("║");setColor(14);
        printf("              QUẢN LÝ THỰC ĐƠN              ");
        setColor(11);printf("║");gotoxy(40, 7);
        printf("╠════════════════════════════════════════════╣");
        gotoxy(40, 8);printf("║");setColor(14);
        printf("  1. Thêm món mới                           ");
        setColor(11);printf("║");gotoxy(40, 9);
        printf("║");setColor(14);
        printf("  2. Xóa món                                ");
        setColor(11);printf("║");gotoxy(40, 10);
        printf("║"); setColor(14);
        printf("  3. Cập nhật thông tin món                 ");
        setColor(11);printf("║");gotoxy(40, 11);printf("║");
        setColor(14);
        printf("  4. Quay lại                               ");
        setColor(11);printf("║");gotoxy(40, 12);
        printf("╚════════════════════════════════════════════╝");
        setColor(10); gotoxy(40, 14);
        printf("Nhập lựa chọn của bạn: ");
        scanf("%d", &lua_chon);
        switch (lua_chon) {
        case 1:
            addMenuItem();
            break;
        case 2:
            deleteMenuItem();
            break;
        case 3:
            updateMenuItem();
            break;
        case 4:
            return;
        default:
            gotoxy(40, 15);
            setColor(12);
            printf("Lựa chọn không hợp lệ!");
            Sleep(1000);
            break;   }   }}
void InputOder(int quantities[])
{
    int code, quantity, total_item = 0;
    printf("Nhap ma mon va so luong mon an (nhap 0 0 de dung): \n");
    while (total_item < 5){
    if (scanf("%d %d", &code, &quantity) != 2) {
            printf("\033[31mNhap loi! Xin vui long thu lai. \033[0m\n");
            while (getchar() != '\n') ;
            continue;}
        if (code == 0 && quantity == 0){
            break;}
        if (code < 1 || code > MAX_ITEMS) {
            printf("\033[31mMa mon ban nhap khong hop le!\033[0m\n");
            continue; }
        if (quantities[code - 1] == 0){
            total_item++;}
        if (quantity < 0){
            printf("So luong mon an phai lon hon 0!\n");
            continue; }
        quantities[code - 1] += quantity; }}
void EditOrder(int quantities[])
{
    int choice, code, quantity;
    setColor(11);gotoxy(45, 5);
    printf("╔════════════════════════════════════════════════╗");
    gotoxy(45, 6);printf("║");
    setColor(14);
    printf("                                                ");
    setColor(11);printf("║"); gotoxy(45, 7);
    printf("║");setColor(14);
    printf("        CHỈNH SỬA CHI TIẾT ĐƠN HÀNG             ");
    setColor(11);printf("║");gotoxy(45, 8);
    printf("║");setColor(14);
    printf("                                                ");
    setColor(11);printf("║");
    gotoxy(45, 9);printf("║"); setColor(14);
    printf("   1. Thêm món                                  ");
    setColor(11); printf("║");gotoxy(45, 10);printf("║"); setColor(14);
    printf("   2. Xóa món                                   ");
    setColor(11);printf("║");gotoxy(45, 11);printf("║");setColor(14);
    printf("   3. Đổi số lượng món                          ");
    setColor(11);printf("║");gotoxy(45, 12);printf("║");setColor(14);
    printf("   4. Hoàn tất chỉnh sửa                        ");
    setColor(11);printf("║");gotoxy(45, 13);
    printf("╚════════════════════════════════════════════════╝");
    setColor(7);
    int y = 15;
    while (1) {
        gotoxy(45, y++);  setColor(10);
        printf("Chọn chức năng: ");gotoxy(45, y++);
        scanf("%d", &choice);
        switch (choice){
        case 1:
            gotoxy(45, y++); setColor(10);
            printf("Thêm món mới và số lượng món:");
            gotoxy(45, y++);
            scanf("%d %d", &code, &quantity);
            if (code < 1 || code > MAX_ITEMS || quantity <= 0) {
                gotoxy(45, y++);   setColor(12);
                printf("Mã món hoặc số lượng không hợp lệ!\n");
                break; }
            if (quantities[code - 1] == 0){
                int total_item = 0;
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (quantities[i] > 0)
                        total_item++;
                    if (total_item >= 5){
                        gotoxy(45, y++);
                        setColor(12);
                        printf("Bạn chỉ được chọn tối đa 5 món!\n");
                        break;  }  }  }
            quantities[code - 1] += quantity;
            gotoxy(45, y++);setColor(10);
            printf("Đã thêm %d món có mã %d.\n", quantity, code);
            break;
        case 2:
            gotoxy(45, y++); setColor(10);
            printf("Nhập mã món cần xóa: ");
            gotoxy(45, y++);scanf("%d", &code);
            if (code < 1 || code > MAX_ITEMS || quantities[code - 1] == 0) {
                gotoxy(45, y++); setColor(12);
                printf("\033[31mMón không tồn tại trong đơn hàng!\033[0m\n");
                break; }
            quantities[code - 1] = 0;
            gotoxy(45, y++);setColor(10);
            printf("Đã xóa món có mã %d.\n", code);
            break;
        case 3:
            gotoxy(45, y++); setColor(10);
            printf("Nhập mã món cần đổi và số lượng mới:");
            gotoxy(45, y++);
            scanf("%d %d", &code, &quantity);
            if (code < 1 || code > MAX_ITEMS || quantity <= 0) {
                gotoxy(45, y++);
                setColor(12);
                printf("Mã món hoặc số lượng không hợp lệ!\n");
                break;}
            if (quantities[code - 1] == 0)  {
                gotoxy(45, y++); setColor(12);
                printf("Món này chưa có trong đơn! Hãy thêm trước.\n");
                break; }
            quantities[code - 1] = quantity;
            gotoxy(45, y++); setColor(10);
            printf("Đã cập nhật số lượng món %d thành %d phần.\n", code, quantity);
            break;
        case 4:
            gotoxy(45, y++); setColor(10);
            printf("Hoàn tất đơn hàng!\n");
            return;
        default:
            gotoxy(45, y++); setColor(12);
            printf("Lựa chọn không hợp lệ! Hãy thử lại.\n");
            break; } }}
void CustomerInformation(KhachHang *KhachMoi)
{
    KhachHang danhSach[MAX_KHACHHANG];
    int soluong = 0;
    FILE *f = fopen("thongtinkhachhang.txt", "r");
    if (f != NULL) {
        char line[200];
        fgets(line, sizeof(line), f);
        fgets(line, sizeof(line), f);
        while (fgets(line, sizeof(line), f) != NULL && soluong < MAX_KHACHHANG)  {
            if (sscanf(line, "%99[^|] | %19[^\n]",
                       danhSach[soluong].hoten,
                       danhSach[soluong].sdt) == 2)  {
                RemoveSpace(danhSach[soluong].hoten);
                RemoveSpace(danhSach[soluong].sdt);
                soluong++; } }
    fclose(f);}
    setColor(11);gotoxy(40, 5);
    printf("╔════════════════════════════════════════════════════════╗");
    gotoxy(40, 6); printf("║"); setColor(14);
    printf("             NHẬP THÔNG TIN KHÁCH HÀNG                  ");
    setColor(11);printf("║");gotoxy(40, 7);
    printf("╠════════════════════════════════════════════════════════╣");
    gotoxy(40, 8);printf("║");setColor(14);
    printf(" Họ tên        : ");
    setColor(7);
    printf("                                       ");
    setColor(11);printf("║");gotoxy(40, 9);
    printf("║");setColor(14);
    printf(" Số điện thoại : ");
    setColor(7);printf("                                       ");
    setColor(11);printf("║");gotoxy(40, 10);
    printf("╚════════════════════════════════════════════════════════╝");
    setColor(7);
    int c;
    while ((c = getchar()) != '\n' && c != EOF); gotoxy(63, 8);
    fgets(KhachMoi->hoten, sizeof(KhachMoi->hoten), stdin);
    KhachMoi->hoten[strcspn(KhachMoi->hoten, "\n")] = '\0';
    gotoxy(63, 9);
    fgets(KhachMoi->sdt, sizeof(KhachMoi->sdt), stdin);
    KhachMoi->sdt[strcspn(KhachMoi->sdt, "\n")] = '\0';
    for (int i = 0; i < soluong; i++){
        if (strcmp(danhSach[i].sdt, KhachMoi->sdt) == 0) {
            gotoxy(45, 12);
            setColor(14);
            printf("Khách hàng này đã tồn tại trong hệ thống.\n");
            setColor(7);
            return;  }}
    f = fopen("thongtinkhachhang.txt", "a");
    if (f == NULL)  {
        gotoxy(45, 12);  setColor(12);
        printf("Không thể mở file để ghi.\n");
        setColor(7);
        return;  }
    if (soluong == 0) {
        fprintf(f, "%-25s | %-15s\n", "Ho ten", "So dien thoai");
        fprintf(f, "-------------------------------------------\n\n");}
    fprintf(f, "%-25s | %-15s\n", KhachMoi->hoten, KhachMoi->sdt);
    fclose(f);
    gotoxy(45, 12);setColor(10);
    printf("Thông tin khách hàng đã được ghi thành công.\n"); setColor(7);
}
double TotalBill(MenuItem menu[], int quantities[])
{
    double tongTien = 0.0;
    int i;
    for (i = 0; i < MAX_ITEMS; i++){
        if (quantities[i] > 0) {
            tongTien += menu[i].gia_tien * quantities[i]; } }
    return tongTien;
}
double discount(double tong_tien)
{
    if (tong_tien >= DISCOUNT_THRESHOLD){
        return tong_tien * (1 - DISCOUNT_RATE);}
    return tong_tien;
}
int CountBill(const char *id)
{
    FILE *file = fopen("hoadon.txt", "r");
    if (file == NULL)
        return 0;
    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), file)){
        if (strstr(line, "MA DON HANG") != NULL) {
            if (strstr(line, id) != NULL)  {
                count++;  } }}
    fclose(file);
    return count;
}
void PrintBill(MenuItem menu[], int quantities[], const char *tenNhanVien)
{
    char ID[9];
    generateID(ID);
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char ngay[10], gio[10];
    sprintf(ngay, "%02d/%02d", tm.tm_mday, tm.tm_mon + 1);
    sprintf(gio, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
    double tongTienBanDau = TotalBill(menu, quantities);
    double tongTienSauGiamGia = discount(tongTienBanDau);
    double soTienGiamGia = tongTienBanDau - tongTienSauGiamGia;
    int soThuTu = CountBill(ID) + 1;
    FILE *file = fopen("hoadon.txt", "a");
    if (file == NULL){
        printf("Khong the mo file de ghi hoa don!\n");
        return; }
    printf("=========================================================\n");
    fprintf(file, "=========================================================\n");
    printf("MOMOVA RESTAURANT \n");
    fprintf(file, "MOMOVA RESTAURANT \n");
    printf("DIA CHI: 735 TRAN CAO VAN, THANH KHE DONG\n");
    fprintf(file, "DIA CHI: 735 TRAN CAO VAN, THANH KHE DONG\n");
    printf("SO DIEN THOAI: 0388172131\n");
    fprintf(file, "SO DIEN THOAI: 0388172131\n");
    printf("EMAIL: momovathankyou@gmail.com\n");
    fprintf(file, "EMAIL: momovathankyou@gmail.com\n");
    printf("=========================================================\n");
    fprintf(file, "=========================================================\n");
    printf("MA DON HANG : %s-%03d\n", ID, soThuTu);
    fprintf(file, "MA DON HANG : %s-%03d\n", ID, soThuTu);
    printf("NGAY DAT HANG : %s\n", ngay);
    fprintf(file, "NGAY DAT HANG : %s\n", ngay);
    printf("THOI GIAN DAT HANG : %s\n", gio);
    fprintf(file, "THOI GIAN DAT HANG : %s\n", gio);
    printf("NHAN VIEN PHU TRACH: %s\n", tenNhanVienDangNhap);
    fprintf(file, "NHAN VIEN PHU TRACH: %s\n", tenNhanVienDangNhap);
    printf("=========================================================\n");
    fprintf(file, "=========================================================\n");
    printf("%-25s %-10s %-10s %-15s\n", "TEN MAT HANG", "GIA", "SL", "TONG TIEN");
    fprintf(file, "%-25s %-10s %-10s %-15s\n", "TEN MAT HANG", "GIA", "SL", "TONG TIEN");
    printf("---------------------------------------------------------\n");
    fprintf(file, "---------------------------------------------------------\n");
    int i;
    for (i = 0; i < MAX_ITEMS; i++){
        if (quantities[i] > 0){
            double tongTienMon = menu[i].gia_tien * quantities[i] * 1000;
            char giaStr[20], tongTienMonStr[20];
            sprintf(giaStr, "%.0f", menu[i].gia_tien);
            sprintf(tongTienMonStr, "%.0f", tongTienMon);
            printf("%-15s %-10s %-10d %-15s\n", menu[i].ten_mon, giaStr, quantities[i], tongTienMonStr);
            fprintf(file, "%-15s %-10s %-10d %-15s\n", menu[i].ten_mon, giaStr, quantities[i], tongTienMonStr);
        } }
    printf("---------------------------------------------------------\n");
    fprintf(file, "---------------------------------------------------------\n");
    printf("TONG TIEN:                          %.0f000  VND\n", tongTienBanDau);
    fprintf(file, "TONG TIEN:                         %.0f000  VND\n", tongTienBanDau);
    if (soTienGiamGia > 0) {
        printf("CHIET KHAU (%.0f%%):                   %.0f000  VND\n", DISCOUNT_RATE * 100, soTienGiamGia);
        fprintf(file, "CHIET KHAU (%.0f%%):                   %.0f000  VND\n", DISCOUNT_RATE * 100, soTienGiamGia);  }
    printf("=========================================================\n");
    fprintf(file, "=========================================================\n");
    printf("TONG CONG:                          %.0f000  VND\n", tongTienSauGiamGia);
    fprintf(file, "TONG CONG:                         %.0f000  VND  \n", tongTienSauGiamGia);
    printf("=========================================================\n");
    printf("CAM ON BAN DA DAT HANG!\n");
    printf("CHUC BAN MOT NGAY TOT LANH!\n");
    printf("=========================================================\n");
    fprintf(file, "=========================================================\n");
    fprintf(file, "CAM ON BAN DA DAT HANG!\n");
    fprintf(file, "CHUC BAN MOT NGAY TOT LANH!\n");
    fprintf(file, "=========================================================\n\n");
    fclose(file);
}
void PrintToTalBill()
{
    char maGiaoDichCanTim[20];
    int found = 0;
    system("cls");
    int boxX = 40, boxY = 8, boxW = 40;
    setColor(11); gotoxy(boxX, boxY);printf("╔");
    for (int i = 0; i < boxW - 2; i++)
     printf("═");
    printf("╗");
    for (int i = 1; i <= 2; i++){
        gotoxy(boxX, boxY + i);  printf("║");
        gotoxy(boxX + boxW - 1, boxY + i); printf("║");  }
    gotoxy(boxX, boxY + 3); printf("╚");
    for (int i = 0; i < boxW - 2; i++)
        printf("═");
    printf("╝"); setColor(14); gotoxy(boxX + 2, boxY + 1);
    printf("Nhap ma giao dich : ");
    setColor(7); gotoxy(boxX + 2, boxY + 2);
    scanf("%s", maGiaoDichCanTim);
    Sleep(200); system("cls");
    FILE *file = fopen("hoadon.txt", "r");
    if (file == NULL){
        setColor(12);
        printf("\nKhong the mo file hoa don!\n");
        return; }
    char line[256];
    int inHoaDon = 0;
    while (fgets(line, sizeof(line), file) != NULL){
        if (strstr(line, "MA DON HANG") != NULL)  {
            char maGiaoDich[20];
            if (sscanf(line, "MA DON HANG : %[^-]", maGiaoDich) == 1) {
                if (strcmp(maGiaoDich, maGiaoDichCanTim) == 0)   {
                    found = 1;
                    inHoaDon = 1;
                    printf("\n%s", line);   }
                else   {
                    inHoaDon = 0;   }  } }
        else if (inHoaDon){
            printf("%s", line);
            if (strstr(line, "CHUC BAN MOT NGAY TOT LANH!") != NULL) {
                if (fgets(line, sizeof(line), file) != NULL)
                    printf("%s", line);
                if (fgets(line, sizeof(line), file) != NULL)
                    printf("%s", line);
                inHoaDon = 0;  } }  }
    fclose(file);
    if (!found) {
        setColor(12);
        printf("\nKhong tim thay hoa don nao voi ma giao dich: %s\n", maGiaoDichCanTim);  }
    setColor(7);
}
void Order()
{
    system("cls");
    MenuItem menu[MAX_ITEMS];
    int count = 0;
    setColor(11);
    printf("|||\\      ///|||   ||||||||||   |||\\    |||   |||      |||\n");
    printf("||| \\    /// |||   |||          ||| \\   |||   |||      |||\n");
    printf("|||  \\  ///  |||   ||||||||||   |||  \\  |||   |||      |||\n");
    printf("|||   \\///   |||   |||          |||   \\ |||   |||      |||\n");
    printf("|||          |||   ||||||||||   |||    \\|||   ||||||||||||\n");
    PrintMenu(menu, &count);
    int quantities[MAX_ITEMS] = {0};
    InputOder(quantities);system("cls");
    EditOrder(quantities);
    Sleep(500);system("cls");
    Sleep(1500);system("cls");
    KhachHang khach;
    CustomerInformation(&khach);
    Sleep(500);system("cls");
    PrintBill(menu, quantities, tenNhanVienDangNhap);
    setColor(10);
    printf("\n\nNhan phim bat ky de quay lai menu chinh...");
    setColor(7);
    while (getchar() != '\n')  ;
    getchar();
}
void PrintTotalBillAction()
{
    system("cls");Sleep(200);
    PrintToTalBill();
    setColor(10);
    printf("\n\nNhan phim bat ky de quay lai menu chinh...");
    setColor(7);
    while (getchar() != '\n') ;
    getchar();
}
int CheckReservation(int ma_ban, const char *thoigian)
{
    FILE *f = fopen("danhsach_datban.txt", "r");
    if (f == NULL)
        return 0;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        int ma_ban_file;
        char thoigian_file[100];
        if (sscanf(line, "Ban %d | Thoi gian: %[^\n]", &ma_ban_file, thoigian_file) == 2)  {
            RemoveSpace(thoigian_file);
            if (ma_ban == ma_ban_file && strcmp(thoigian_file, thoigian) == 0) {
                fclose(f);
                return 1;  }  }  }
    fclose(f);
    return 0;
}
void Reservation()
{
    int ma_ban;
    char thoi_gian[100];
    printf("Nhap ma ban muon dat (1-%d): ", MAX_TABLE);
    scanf("%d", &ma_ban);
    if (ma_ban < 1 || ma_ban > MAX_TABLE) {
        printf("\033[31mMa ban khong hop le!\033[0m\n");
        return; }
    getchar();
    printf("Nhap thoi gian dat ban (vd: 18:00 05/04/2025): ");
    fgets(thoi_gian, sizeof(thoi_gian), stdin);
    thoi_gian[strcspn(thoi_gian, "\n")] = '\0';
    RemoveSpace(thoi_gian);
    if (CheckReservation(ma_ban, thoi_gian)){
        printf("\033[31mBan %d da duoc dat vao luc %s!\033[0m\n", ma_ban, thoi_gian);
        return; }
    FILE *f = fopen("danhsach_datban.txt", "a");
    if (f == NULL) {
        printf("Khong the mo file de ghi!\n");}
    fprintf(f, "Ban %d | Thoi gian: %s\n", ma_ban, thoi_gian); fclose(f);
    printf("\033[32mDat ban thanh cong!\033[0m\n");
}
void ShowReservation()
{
    char ngay_can_xem[20];
    int c;
    while ((c = getchar()) != '\n' && c != EOF)   ;
    printf("Nhap ngay can xem (vd: 05/04/2025): ");
    fgets(ngay_can_xem, sizeof(ngay_can_xem), stdin);
    ngay_can_xem[strcspn(ngay_can_xem, "\n")] = '\0';
    FILE *f = fopen("danhsach_datban.txt", "r");
    if (f == NULL) {
        printf("Khong co du lieu dat ban.\n");
        return;  }
    printf("\n===== DANH SACH BAN DA DAT NGAY %s =====\n", ngay_can_xem);
    char line[256];
    int so_ban_da_dat = 0, so_luong = 0;
    struct DatBan ds_dat_ban[MAX_TABLE];
    while (fgets(line, sizeof(line), f)) {
        int ma_ban;
        char thoi_gian[100];
        if (sscanf(line, "Ban %d | Thoi gian: %[^\n]", &ma_ban, thoi_gian) == 2) {
            if (strstr(thoi_gian, ngay_can_xem))  {
                char gio[10] = "";
                sscanf(thoi_gian, "%[^ ]", gio);
                ds_dat_ban[so_luong].ma_ban = ma_ban;
                strcpy(ds_dat_ban[so_luong].thoi_gian, thoi_gian);
                strcpy(ds_dat_ban[so_luong].gio, gio);
                so_luong++;
                so_ban_da_dat++;  } } }
    fclose(f);
    if (so_ban_da_dat == 0){
        printf("Khong co ban nao duoc dat trong ngay %s!\n", ngay_can_xem);
        return;}
    int i, j;
    for (i = 0; i < so_luong - 1; i++){
        for (j = i + 1; j < so_luong; j++) {
            if (strcmp(ds_dat_ban[i].gio, ds_dat_ban[j].gio) > 0)   {
                struct DatBan temp = ds_dat_ban[i];
                ds_dat_ban[i] = ds_dat_ban[j];
                ds_dat_ban[j] = temp;  }}}
    printf("\n%-10s %-20s\n", "Ma Ban", "Thoi Gian");
    printf("--------------------------------\n");
    for (i = 0; i < so_luong; i++) {
        printf("%-10d %-20s\n", ds_dat_ban[i].ma_ban, ds_dat_ban[i].thoi_gian); }
    printf("\nTong so ban da dat: %d\n", so_ban_da_dat);
    int so_ban_trong = MAX_TABLE - so_ban_da_dat;
    printf("So ban con trong: %d\n", so_ban_trong);
}
void Delete()
{
    int ma_ban,c;
    char ngay_can_xoa[20], thoi_gian_day_du[100];
    int found = 0;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("Nhap ngay cua ban can huy (vd: 05/04/2025): ");
    fgets(ngay_can_xoa, sizeof(ngay_can_xoa), stdin);
    ngay_can_xoa[strcspn(ngay_can_xoa, "\n")] = '\0';
    FILE *f = fopen("danhsach_datban.txt", "r");
    if (f == NULL)  {
        printf("Khong co du lieu dat ban.\n");
        return; }
    int ban_dat[MAX_TABLE + 1] = {0};
    char thoi_gian_ban[MAX_TABLE + 1][100];
    int i;
    for (i = 1; i <= MAX_TABLE; i++)
     strcpy(thoi_gian_ban[i], "");
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        int ma_ban_file;
        char thoi_gian[100];
        if (sscanf(line, "Ban %d | Thoi gian: %[^\n]", &ma_ban_file, thoi_gian) == 2) {
            if (strstr(thoi_gian, ngay_can_xoa))   {
                ban_dat[ma_ban_file] = 1;
                strcpy(thoi_gian_ban[ma_ban_file], thoi_gian);  }  } }
    fclose(f);
    printf("\n===== DANH SACH BAN DA DAT NGAY %s =====\n", ngay_can_xoa);
    int co_dat = 0;
    for (i = 1; i <= MAX_TABLE; i++) {
        if (ban_dat[i]) {
            printf("Ban %d: %s\n", i, thoi_gian_ban[i]);
            co_dat = 1;  } }
    if (!co_dat) {
        printf("Khong co ban nao duoc dat trong ngay nay!\n");
        return; }
    printf("\nNhap ma ban muon huy dat (1-%d): ", MAX_TABLE);
    scanf("%d", &ma_ban);
    if (ma_ban < 1 || ma_ban > MAX_TABLE || !ban_dat[ma_ban]){
        printf("\033[31mMa ban khong hop le hoac ban nay chua duoc dat!\033[0m\n");
        return;}
    strcpy(thoi_gian_day_du, thoi_gian_ban[ma_ban]);
    f = fopen("danhsach_datban.txt", "r");
    FILE *temp = fopen("temp_datban.txt", "w");
    if (temp == NULL){
        printf("Loi khi tao file tam.\n");
        fclose(f);
        return; }
    while (fgets(line, sizeof(line), f)) {
        int ma_ban_file;
        char thoi_gian_file[100];
        if (sscanf(line, "Ban %d | Thoi gian: %[^\n]", &ma_ban_file, thoi_gian_file) == 2)  {
            if (!(ma_ban == ma_ban_file && strcmp(thoi_gian_file, thoi_gian_day_du) == 0))   {
                fprintf(temp, "%s", line);  }
            else  {
                found = 1;  }}
        else{
            fprintf(temp, "%s", line); }}
    fclose(f);
    fclose(temp);
    if (found)   {
        remove("danhsach_datban.txt");
        rename("temp_datban.txt", "danhsach_datban.txt");
        printf("\033[32mHuy dat ban thanh cong!\033[0m\n"); }
    else{
        remove("temp_datban.txt");
        printf("\033[31mKhong the huy dat ban!\033[0m\n"); }
}
void menuQuanLyDatBan()
{
    int lua_chon;
    while (1){
        system("cls");  setColor(11); gotoxy(40, 5);
        printf("╔════════════════════════════════════════════╗");
        gotoxy(40, 6); printf("║");setColor(14);
        printf("           QUẢN LÝ ĐẶT BÀN                  ");
        setColor(11);printf("║");gotoxy(40, 7);
        printf("╠════════════════════════════════════════════╣");
        gotoxy(40, 8);printf("║"); setColor(14);
        printf(" 1. Đặt bàn                                 ");
        setColor(11);printf("║");gotoxy(40, 9);
        printf("║");setColor(14);
        printf(" 2. Xem danh sách bàn đã đặt                ");
        setColor(11);printf("║");gotoxy(40, 10);printf("║");
        setColor(14);
        printf(" 3. Hủy đặt bàn                             ");
        setColor(11);printf("║");gotoxy(40, 11);
        printf("║");setColor(14);
        printf(" 4. Thoát                                   ");
        setColor(11);printf("║");gotoxy(40, 12);
        printf("╚════════════════════════════════════════════╝");
        setColor(10);gotoxy(40, 14);
        printf("Nhập lựa chọn của bạn: ");
        scanf("%d", &lua_chon);
        switch (lua_chon) {
        case 1:
            Reservation();
            Sleep(1000);
            break;
        case 2:
            ShowReservation();
            Sleep(1000);
            break;
        case 3:
            Delete();
            Sleep(1000);
            break;
        case 4:
            gotoxy(40, 14);
            printf("Đã thoát khỏi chương trình!\n");
            Sleep(500);
            return;
        default:
            printf("\033[31mLựa chọn không hợp lệ!\033[0m\n");
            Sleep(1000);
            break; } }
}
void ReserveTable()
{
    system("cls");
    menuQuanLyDatBan();Sleep(1500);
}
void printAsciiArt()
{
    setColor(12);
    gotoxy(33,1);      printf("██╗    ██╗███████╗██╗      ██████╗ ██████╗ ███╗   ███╗███████╗\n");
    gotoxy(33,2);      printf("██║    ██║██╔════╝██║     ██╔════╝██╔═══██╗████╗ ████║██╔════╝\n");
    gotoxy(33,3);      printf("██║ █╗ ██║█████╗  ██║     ██║     ██║   ██║██╔████╔██║█████╗  \n");
    gotoxy(33,4);      printf("██║███╗██║██╔══╝  ██║     ██║     ██║   ██║██║╚██╔╝██║██╔══╝  \n");
    gotoxy(33,5);      printf("╚███╔███╔╝███████╗███████╗╚██████╗╚██████╔╝██║ ╚═╝ ██║███████╗\n");
    gotoxy(33,6);      printf(" ╚══╝╚══╝ ╚══════╝╚══════╝ ╚═════╝ ╚═════╝ ╚═╝     ╚═╝╚══════╝\n");
}
void printMenuBanner()
{
  setColor(4);
    printf("      __  __  ____  __  __  ______      __       _____  ______  _____ _______      _    _ _____           _   _ _______ \n");
    printf("     |  \\/  |/ __ \\|  \\/  |/ __ \\ \\    / /\\     |  __ \\|  ____|/ ____|__   __|/\\  | |  | |  __ \\    /\\   | \\ | |__   __|\n");
    printf("     | \\  / | |  | | \\  / | |  | \\ \\  / /  \\    | |__) | |__  | (___    | |  /  \\ | |  | | |__) |  /  \\  |  \\| |  | |   \n");
    printf("     | |\\/| | |  | | |\\/| | |  | |\\ \\/ / /\\ \\   |  _  /|  __|  \\___ \\   | | / /\\ \\| |  | |  _  /  / /\\ \\ | . ` |  | |   \n");
    printf("     | |  | | |__| | |  | | |__| | \\  / ____ \\  | | \\ \\| |____ ____) |  | |/ ____ | |__| | | \\ \\ / ____ \\| |\\  |  | |   \n");
    printf("     |_|  |_|\\____/|_|  |_|\\____/   \\/_/    \\_\\ |_|  \\_|______|_____/   |_/_/    \\_\\____/|_|  \\_/_/    \\_|_| \\_|  |_|   \n");
}
void drawMenu(Button buttons[], int count)
{
    system("cls");
    if (!isLoggedIn) {
        printAsciiArt(); }
    else {
        printMenuBanner(); }
    for (int i = 0; i < count; i++){
        setColor(10);
        drawButton(buttons[i]); }
}
void handleMouseEvents(int mouseX, int mouseY, Button *buttons, int count)
{
    for (int i = 0; i < count; i++) {
        Button btn = buttons[i];
        if (mouseX >= btn.x && mouseX <= btn.x + btn.width &&
            mouseY >= btn.y && mouseY <= btn.y + 2) {
            setColor(14);
            drawButton(btn);setColor(10);
            drawButton(btn);
            if (btn.action != NULL) {
                btn.action();     }
            break;  } }}
void checkMouseClick(Button *buttons, int count)
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD numRead;
    INPUT_RECORD inputRecord;
    SetConsoleMode(hInput, ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT | ENABLE_MOUSE_INPUT);
    while (1) {
        ReadConsoleInput(hInput, &inputRecord, 1, &numRead);
        if (inputRecord.EventType == MOUSE_EVENT)  {
            MOUSE_EVENT_RECORD mer = inputRecord.Event.MouseEvent;
            if (mer.dwEventFlags == 0 && (mer.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))   {
                int mouseX = mer.dwMousePosition.X;
                int mouseY = mer.dwMousePosition.Y;
                handleMouseEvents(mouseX, mouseY, buttons, count); }    }  }
            }
int main()
{
    system("chcp 65001 >nul"); system("cls");
    hideCursor();
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    int width = 25,spacingY = 5;
    int startX = (consoleWidth - width) / 2;
    int startY = consoleHeight / 4;
    Button loginMenu[] = {
        {startX, startY + 4 , width, " LOGIN", loginAction},
        {startX, startY + 8 , width, " EXIT", exitProgram}};
    int loginCount = sizeof(loginMenu) / sizeof(loginMenu[0]);
    Button mainMenu[] = {
        {startX, startY + 0 * spacingY, width, " ORDER", Order},
        {startX, startY + 1 * spacingY, width, " RESERVE TABLE", ReserveTable},
        {startX, startY + 2 * spacingY, width, " PRINT TOTAL BILL", PrintTotalBillAction},
        {startX, startY + 3 * spacingY, width, " EXIT", exitProgram}};
    int mainCount = sizeof(mainMenu) / sizeof(mainMenu[0]);
    Button adminMenu[] = {
        {startX, startY + 0 * spacingY, width, " ORDER", Order},
        {startX, startY + 1 * spacingY, width, " RESERVE TABLE", ReserveTable},
        {startX, startY + 2 * spacingY, width, " PRINT TOTAL BILL", PrintTotalBillAction},
        {startX, startY + 3 * spacingY, width, " MANAGE MENU", menuManagement}, // Admin only option
        {startX, startY + 4 * spacingY, width, " EXIT", exitProgram}};
    int adminCount = sizeof(adminMenu) / sizeof(adminMenu[0]);
    while (1) {
        Button *currentMenu;
        int currentCount;
        if (!isLoggedIn) {
            currentMenu = loginMenu;
            currentCount = loginCount; }
        else if (isAdmin) {
            currentMenu = adminMenu;
            currentCount = adminCount; }
        else{
            currentMenu = mainMenu;
         currentCount = mainCount; }
        if (needRedraw) {
            drawMenu(currentMenu, currentCount);
            needRedraw = 0;}
        HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
        DWORD numRead;
        INPUT_RECORD inputRecord;
        SetConsoleMode(hInput, ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT | ENABLE_MOUSE_INPUT);
        if (ReadConsoleInput(hInput, &inputRecord, 1, &numRead) && numRead > 0){
            if (inputRecord.EventType == MOUSE_EVENT)  {
                MOUSE_EVENT_RECORD mer = inputRecord.Event.MouseEvent;
                if (mer.dwEventFlags == 0 && (mer.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))  {
                    int mouseX = mer.dwMousePosition.X;
                    int mouseY = mer.dwMousePosition.Y;
                    for (int i = 0; i < currentCount; i++) {
                       Button btn = currentMenu[i];
                        if (mouseX >= btn.x && mouseX <= btn.x + btn.width &&
                            mouseY >= btn.y && mouseY <= btn.y + 2) {
                            setColor(14);    drawButton(btn);
                            setColor(10);drawButton(btn);
                            if (btn.action != NULL){
                                btn.action();
                                needRedraw = 1; }
                            break; } } } } }}
    return 0;
}