    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <ctype.h>

    #define MAX_CATEGORY 100
    #define MAX_PRODUCT 100

    typedef struct {
        char categoryId[10];
        char categoryName[20];
    } Category;

    Category categories[MAX_CATEGORY] = {
        {"01", "Ao"},
        {"02", "Thuc pham"},
        {"03", "Dep"},
        {"04", "Quan"},
        {"05", "Giay"}
    };
    int categoryCount = 5;
    void checkPass() {
        char username[50], password[50];
        char adminUser[] = "hoang";
        char adminPass[] = "12345";

        while (1) {
            printf("Nhap tai khoan: ");
            fgets(username, sizeof(username), stdin);
            username[strcspn(username, "\n")] = '\0';

            printf("Nhap mat khau: ");
            fgets(password, sizeof(password), stdin);
            password[strcspn(password, "\n")] = '\0';

            if (strcmp(username, adminUser) == 0 && strcmp(password, adminPass) == 0) {
                printf("Dang nhap thanh cong!\n");
                break;
            } else {
                printf("Sai tai khoan hoac mat khau. Vui long thu lai.\n\n");
            }
        }
    }

    // hàm chuyển chữ thường
    void toLowerCase(char *str) {
        for (int i = 0; str[i]; i++) {
            str[i] = tolower((unsigned char) str[i]);
        }
    }


    // kiểm tra khoảng trắng
    int isBlank(const char *str) {
        for (int i = 0; str[i] != '\0'; i++) {
            if (!isspace((unsigned char)str[i])) return 0;
        }
        return 1;
    }

    // Kiểm tra trùng ID
    int isDuplicateId(const char *id) {
        for (int i = 0; i < categoryCount; i++)
            if (strcmp(categories[i].categoryId, id) == 0) return 1;
        return 0;
    }

    // Kiểm tra trùng tên danh mục
    int isDuplicateCategory(const char *category) {
        char newTemp[50];
        strcpy(newTemp, category);
        for (int i = 0; newTemp[i]; i++) newTemp[i] = tolower((unsigned char)newTemp[i]);

        for (int i = 0; i < categoryCount; i++) {
            char existing[50];
            strcpy(existing, categories[i].categoryName);
            for (int j = 0; existing[j]; j++) existing[j] = tolower((unsigned char)existing[j]);

            if (strcmp(existing, newTemp) == 0) return 1;
        }
        return 0;
    }


    // Xóa khoảng trắng đầu/cuối
    void trim(char *str) {
        char *start = str;
        while (*start && isspace((unsigned char)*start)) start++;
        if (start != str) memmove(str, start, strlen(start) + 1);

        char *end = str + strlen(str) - 1;
        while (end >= str && isspace((unsigned char)*end)) end--;
        *(end + 1) = '\0';
    }
    //hàm bỏ dấu cách
    void normalizeString(char *str) {
        trim(str);

        // Xóa khoảng trắng thừa giữa các từ
        int i, x;
        int len = strlen(str);
        int space = 0;
        for (i = x = 0; i < len; i++) {
            if (isspace(str[i])) {
                if (!space) {
                    str[x++] = ' ';
                    space = 1;
                }
            } else {
                str[x++] = str[i];
                space = 0;
            }
        }
        str[x] = '\0';
    }

    int exitOrBack() {
        char choice;
        printf("\nGo back(b)? or Exit(0)?: ");
        getchar();
        scanf("%c", &choice);
        if (choice == '0') {
            printf("\nExiting program...\n");
            exit(0);
        }
        return 1;
    }
    void showAllCategories() {
        if (categoryCount == 0) {
            printf("\nDanh sach danh muc trong!\n");
        } else {
            printf("\n**** Danh sach Danh Muc ****\n");
            printf("|-----|-------------------|----------------------|\n");
            printf("| STT |   ID Danh Muc     | Ten danh muc         |\n");
            printf("|=====|===================|======================|\n");
            for (int i = 0; i < categoryCount; i++) {
                printf("| %-3d | %-17s | %-20s |\n",
                       i + 1,
                       categories[i].categoryId,
                       categories[i].categoryName);
                printf("|-----|-------------------|----------------------|\n");
            }
        }
        exitOrBack();
    }
    int nextCategoryId = 6;
    void addCategory() {
        if (categoryCount >= MAX_CATEGORY) {
            printf("Danh sach danh muc da day!\n");
            return;
        }

        Category c;
        getchar();
        sprintf(c.categoryId, "%02d", nextCategoryId++);

        while (1) {
            printf("Nhap ten danh muc: ");
            fgets(c.categoryName, sizeof(c.categoryName), stdin);
            c.categoryName[strcspn(c.categoryName, "\n")] = '\0';

            normalizeString(c.categoryName);

            if (isBlank(c.categoryName)) {
                printf("Ten danh muc khong duoc rong!\n");
                continue;
            }
            if (strlen(c.categoryName) > 19) {
                printf("Ten danh muc qua dai (toi da 19 ky tu)!\n");
                continue;
            }
            if (isDuplicateCategory(c.categoryName)) {
                printf("Ten danh muc da ton tai!\n");
                continue;
            }
            break;
        }

        categories[categoryCount++] = c;
        printf("\nDanh muc da duoc them thanh cong! (ID: %s)\n", c.categoryId);
        exitOrBack();
    }

    void editCategory() {
        if (categoryCount == 0) {
            printf("\nDanh sach danh muc trong!\n");
            return;
        }

        char id[10];
        getchar();
        printf("\nNhap ma danh muc muon sua: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';
        trim(id);

        for (int i = 0; id[i]; i++) {
            id[i] = tolower((unsigned char)id[i]);
        }

        int found = -1;
        for (int i = 0; i < categoryCount; i++) {
            char tempId[10];
            strcpy(tempId, categories[i].categoryId);
            for (int j = 0; tempId[j]; j++) {
                tempId[j] = tolower((unsigned char)tempId[j]);
            }

            if (strcmp(tempId, id) == 0) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            printf("\nKhong tim thay danh muc voi ma: %s\n", id);
            return;
        }

        printf("\nThong tin hien tai:\n");
        printf("Ma: %s | Ten: %s\n",
               categories[found].categoryId, categories[found].categoryName);

        printf("\nNhap ten moi: ");
        char newName[50];
        fgets(newName, sizeof(newName), stdin);
        newName[strcspn(newName, "\n")] = '\0';
        trim(newName);

        if (isBlank(newName)) {
            printf("\nTen danh muc khong duoc rong!\n");
            return;
        }

        for (int i = 0; i < categoryCount; i++) {
            if (i == found) continue;
            char existing[50], newTemp[50];
            strcpy(existing, categories[i].categoryName);
            strcpy(newTemp, newName);
            for (int j = 0; existing[j]; j++) existing[j] = tolower((unsigned char)existing[j]);
            for (int j = 0; newTemp[j]; j++) newTemp[j] = tolower((unsigned char)newTemp[j]);

            if (strcmp(existing, newTemp) == 0) {
                printf("\nTen danh muc da ton tai!\n");
                return;
            }
        }

        strcpy(categories[found].categoryName, newName);
        printf("\nDanh muc da duoc cap nhat thanh cong!\n");
        exitOrBack();
    }

    void deleteCategory() {
        if (categoryCount == 0) { printf("\nDanh sach danh muc trong!\n"); return; }

        char id[10];
        getchar();
        printf("\nNhap ma danh muc muon xoa: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';
        trim(id);

        int exists = 0;
        for (int i = 0; i < categoryCount; i++)
            if (strcmp(categories[i].categoryId, id) == 0) { exists = 1; break; }

        if (!exists) { printf("\nKhong tim thay danh muc co ma: %s\n", id); return; }

        char confirm;
        printf("Ban co chac muon xoa danh muc '%s'? (y/n): ", id);
        scanf(" %c", &confirm);
        if (confirm != 'y' && confirm != 'Y') { printf("\nDa huy xoa.\n"); return; }

        int newCount = 0;
        for (int i = 0; i < categoryCount; i++)
            if (strcmp(categories[i].categoryId, id) != 0) categories[newCount++] = categories[i];
        categoryCount = newCount;

        printf("\nXoa danh muc '%s' thanh cong!\n", id);
        exitOrBack();
    }

    void sortCategory() {
        if (categoryCount == 0) {
            printf("\nDanh sach danh muc trong!\n");
            return;
        }

        int choice;
        printf("\n*** SAP XEP DANH MUC ***\n");
        printf("1. Sap xep theo ID\n");
        printf("2. Sap xep theo Ten danh muc\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int subChoice;
            printf("\n*** SAP XEP THEO ID ***\n");
            printf("1. Tang dan\n");
            printf("2. Giam dan \n");
            printf("Nhap lua chon: ");
            scanf("%d", &subChoice);

            for (int i = 0; i < categoryCount - 1; i++) {
                for (int j = i + 1; j < categoryCount; j++) {
                    int cmp = strcmp(categories[i].categoryId, categories[j].categoryId);
                    if ((subChoice == 1 && cmp > 0) || (subChoice == 2 && cmp < 0)) {
                        Category temp = categories[i];
                        categories[i] = categories[j];
                        categories[j] = temp;
                    }
                }
            }

            printf("\nDanh muc da duoc sap xep theo ID thanh cong!\n");
            showAllCategories();
        }

        else if (choice == 2) {
            int subChoice;
            printf("\n*** SAP XEP THEO TEN DANH MUC ***\n");
            printf("1. Tang dan (A -> Z)\n");
            printf("2. Giam dan (Z -> A)\n");
            printf("Nhap lua chon: ");
            scanf("%d", &subChoice);

            for (int i = 0; i < categoryCount - 1; i++) {
                for (int j = i + 1; j < categoryCount; j++) {
                    int cmp = strcmp(categories[i].categoryName, categories[j].categoryName);
                    if ((subChoice == 1 && cmp > 0) || (subChoice == 2 && cmp < 0)) {
                        Category temp = categories[i];
                        categories[i] = categories[j];
                        categories[j] = temp;
                    }
                }
            }

            printf("\nDanh muc da duoc sap xep theo ten thanh cong!\n");
            showAllCategories();
        }
        else {
            printf("\nLua chon khong hop le!\n");
        }
    }


    void searchCategory() {
        if (categoryCount == 0) {
            printf("\nDanh sach danh muc trong!\n");
            return;
        }

        int choice;
        printf("\n*** TIM KIEM DANH MUC ***\n");
        printf("1. Tim theo ID danh muc\n");
        printf("2. Tim theo ten danh muc\n");
        printf("0. Quay lai\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 0) return;

        char keyword[50];
        printf("\nNhap tu khoa tim kiem: ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';
        trim(keyword);

        if (isBlank(keyword)) {
            printf("\nTu khoa tim kiem khong duoc rong!\n");
            return;
        }

        int found = 0;
        printf("\n**** Ket qua tim kiem ****\n");
        printf("|-----|-------------------|----------------------|\n");
        printf("| STT |   ID Danh Muc     | Ten danh muc         |\n");
        printf("|=====|===================|======================|\n");

        for (int i = 0; i < categoryCount; i++) {
            if (choice == 1) {
                if (strstr(categories[i].categoryId, keyword) != NULL) {
                    printf("| %-3d | %-17s | %-20s |\n",
                           i + 1,
                           categories[i].categoryId,
                           categories[i].categoryName);
                    printf("|-----|-------------------|----------------------|\n");
                    found = 1;
                }
            } else if (choice == 2) {
                char tempName[50], lowerKeyword[50];
                strcpy(tempName, categories[i].categoryName);
                strcpy(lowerKeyword, keyword);

                for (int j = 0; tempName[j]; j++) {
                    tempName[j] = tolower((unsigned char)tempName[j]);
                }
                for (int j = 0; lowerKeyword[j]; j++) {
                    lowerKeyword[j] = tolower((unsigned char)lowerKeyword[j]);
                }

                if (strstr(tempName, lowerKeyword) != NULL) {
                    printf("| %-3d | %-17s | %-20s |\n",
                           i + 1,
                           categories[i].categoryId,
                           categories[i].categoryName);
                    printf("|-----|-------------------|----------------------|\n");
                    found = 1;
                }
            }
        }

        if (!found) {
            printf("\nKhong tim thay danh muc voi tu khoa: '%s'\n", keyword);
        }

        exitOrBack();
    }


    // Menu quản lý danh mục
    void categoryMenu() {
        int choice;
        do {
            printf("\n*** QUAN LY DANH MUC ***\n");
            printf("============================\n");
            printf("[1] Them danh muc\n");
            printf("[2] Hien thi danh sach danh muc\n");
            printf("[3] Sua danh muc\n");
            printf("[4] Xoa danh muc\n");
            printf("[5] Sap xep danh muc\n");
            printf("[6] Tim kiem san pham theo ten\n");
            printf("[0] Quay lai menu chinh\n");
            printf("============================\n");
            printf("Nhap lua chon: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: addCategory(); break;
                case 2: showAllCategories(); break;
                case 3: editCategory(); break;
                case 4: deleteCategory(); break;
                case 5: sortCategory(); break;
                case 6: searchCategory(); break;
                case 0: printf("\nDang quay lai menu chinh...\n"); break;
                default: printf("Lua chon khong hop le! Thu lai.\n");
            }
        } while (choice != 0);
    }

    typedef struct {
        char productId[10];
        char categoryId[10];
        char categoryName[10];
        char productName[20];
        int quantity;
        int price;
    } Product;

    Product products[MAX_PRODUCT] = {
        {"01", "01", "Ao",   "Ao so mi",     12, 20000},
   {"02", "04", "Quan", "Quan Thun",    15, 120000},
   {"03", "05", "Giay", "Giay the thao", 4, 30000},
   {"04", "02", "Thuc Pham", "Sua bo",     14, 320000},
   {"05", "03", "Dep",   "Dep kaki",      12, 350000}
    };

    int productCount = 5;
    int nextProductId = 6; // bắt đầu từ 6 vì đã có 5 sản phẩm



void showAllProducts() {
    if (productCount == 0) {
        printf("\nDanh sach san pham trong!\n");
    } else {
        printf("\n************************ DANH SACH SAN PHAM ************************\n");
        printf("|-----|--------------|------------------------|------------|------------|\n");
        printf("| STT |   Ma SP      | Ten San Pham           | So Luong   | Gia Tien   |\n");
        printf("|=====|==============|========================|============|============|\n");
        for (int i = 0; i < productCount; i++) {
            printf("| %-3d | %-12s | %-22s | %-10d | %-10d |\n",
                   i + 1,
                   products[i].productId,
                   products[i].productName,
                   products[i].quantity,
                   products[i].price);
            printf("|-----|--------------|------------------------|------------|------------|\n");
        }
    }
    exitOrBack();
}

void addNewProduct() {
    if (productCount >= MAX_PRODUCT) {
        printf("Danh sach san pham da day!\n");
        return;
    }

    Product p;
    char buffer[50];
    int categoryIndex = -1;
    getchar(); // Clear input buffer

    sprintf(p.productId, "%02d", nextProductId++);

    while (1) {
        printf("\n--- Danh sach danh muc hien co ---\n");
        printf("\n**** Danh sach Danh Muc ****\n");
        printf("|-----|-------------------|----------------------|\n");
        printf("| STT |   ID Danh Muc     | Ten danh muc         |\n");
        printf("|=====|===================|======================|\n");
        for (int i = 0; i < categoryCount; i++) {
            printf("| %-3d | %-17s | %-20s |\n",
                   i + 1,
                   categories[i].categoryId,
                   categories[i].categoryName);
            printf("|-----|-------------------|----------------------|\n");
        }

        printf("------------------------------------\n");
        printf("Nhap ID danh muc cho san pham: ");
        fgets(p.categoryId, sizeof(p.categoryId), stdin);
        p.categoryId[strcspn(p.categoryId, "\n")] = '\0';
        trim(p.categoryId);

        int found = 0;
        for (int i = 0; i < categoryCount; i++) {
            if (strcmp(categories[i].categoryId, p.categoryId) == 0) {
                found = 1;
                categoryIndex = i;
                break;
            }
        }

        if (found) {
            strcpy(p.categoryName, categories[categoryIndex].categoryName);
            printf("Da chon danh muc: %s\n", p.categoryName);
            break;
        } else {
            printf("Loi: Ma danh muc '%s' khong ton tai. Vui long nhap lai!\n", p.categoryId);
        }
    }

    while (1) {
        printf("Nhap ten san pham: ");
        fgets(p.productName, sizeof(p.productName), stdin);
        p.productName[strcspn(p.productName, "\n")] = '\0';
        trim(p.productName);
        if (isBlank(p.productName)) { printf("Ten san pham khong duoc rong!\n"); continue; }
        break;
    }

    while (1) {
        printf("Nhap so luong: ");
        fgets(buffer, sizeof(buffer), stdin);
        p.quantity = atoi(buffer);
        if (p.quantity <= 0) { printf("So luong phai la so nguyen duong!\n"); continue; }
        break;
    }

    while (1) {
        printf("Nhap gia: ");
        fgets(buffer, sizeof(buffer), stdin);
        p.price = atoi(buffer);
        if (p.price <= 0) { printf("Gia phai la so nguyen duong!\n"); continue; }
        break;
    }

    products[productCount++] = p;
    printf("\nSan pham da duoc them thanh cong!\n");
    exitOrBack();
}


    void editProduct() {
    if (productCount == 0) {
        printf("\nDanh sach san pham trong!\n");
        return;
    }

    char id[10];
    getchar();
    printf("\nNhap ma san pham muon sua: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    trim(id);

    int found = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nKhong tim thay san pham voi ma: %s\n", id);
        return;
    }

    printf("\nThong tin san pham hien tai:\n");
    printf("Ma SP: %s | Ten: %s | SL: %d | Gia: %d\n",
           products[found].productId,
           products[found].productName, products[found].quantity, products[found].price);

    int choice;
    char buf[50];

    do {
        printf("\n--- Chon thong tin muon sua ---\n");
        printf("1. Ten san pham\n");
        printf("2. So luong\n");
        printf("3. Gia\n");
        printf("0. Quay lai\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar(); // Clear the buffer

        switch (choice) {
            case 1:
                printf("Nhap ten san pham moi: ");
                fgets(buf, sizeof(buf), stdin);
                buf[strcspn(buf, "\n")] = '\0';
                trim(buf);
                if (!isBlank(buf)) {
                    strcpy(products[found].productName, buf);
                    printf("\nTen san pham da duoc cap nhat thanh cong!\n");
                } else {
                    printf("\nTen san pham khong duoc de trong.\n");
                }
                break;
            case 2:
                printf("Nhap so luong moi: ");
                fgets(buf, sizeof(buf), stdin);
                buf[strcspn(buf, "\n")] = '\0';
                trim(buf);
                if (!isBlank(buf) && atoi(buf) > 0) {
                    products[found].quantity = atoi(buf);
                    printf("\nSo luong da duoc cap nhat thanh cong!\n");
                } else {
                    printf("\nSo luong phai la so nguyen duong.\n");
                }
                break;
            case 3:
                printf("Nhap gia moi: ");
                fgets(buf, sizeof(buf), stdin);
                buf[strcspn(buf, "\n")] = '\0';
                trim(buf);
                if (!isBlank(buf) && atoi(buf) > 0) {
                    products[found].price = atoi(buf);
                    printf("\nGia san pham da duoc cap nhat thanh cong!\n");
                } else {
                    printf("\nGia phai la so nguyen duong.\n");
                }
                break;
            case 0:

                break;
            default:
                printf("Lua chon khong hop le! Vui long thu lai.\n");
                break;
        }
    } while (choice != 0);
}

    void deleteProduct() {
        if (productCount == 0) { printf("\nDanh sach san pham trong!\n"); return; }

        char id[20];
        getchar();
        printf("\nNhap MA SAN PHAM muon xoa: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';
        trim(id);

        int exists = 0;
        for (int i = 0; i < productCount; i++)
            if (strcmp(products[i].productId, id) == 0) { exists = 1; break; }

        if (!exists) { printf("\nKhong tim thay san pham co ma: %s\n", id); return; }

        char confirm;
        printf("Ban co chac muon xoa san pham '%s'? (y/n): ", id);
        scanf(" %c", &confirm);
        if (confirm != 'y' && confirm != 'Y') { printf("\nDa huy xoa.\n"); return; }

        int newCount = 0;
        for (int i = 0; i < productCount; i++)
            if (strcmp(products[i].productId, id) != 0) products[newCount++] = products[i];
        productCount = newCount;

        printf("\nXoa san pham '%s' thanh cong!\n", id);
        exitOrBack();
    }

    void searchProductByName() {
        char keyword[50], tempName[50], tempKey[50];
        getchar();
        printf("\nNhap ten san pham muon tim kiem: ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';
        trim(keyword);

        if (isBlank(keyword)) {
            printf("Tu khoa khong duoc rong!\n");
            return;
        }

        strcpy(tempKey, keyword);
        toLowerCase(tempKey);

        int found = 0;
        printf("\n**** Ket qua tim kiem san pham ****\n");
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");
        printf("|STT|   Ma SP  |  Loai danh muc     |  Ten San Pham      | So Luong |   Gia    |\n");
        printf("|===|==========|====================|====================|==========|==========|\n");

        for (int i = 0; i < productCount; i++) {
            strcpy(tempName, products[i].productName);
            toLowerCase(tempName);

            if (strstr(tempName, tempKey) != NULL) {
                printf("|%-3d|%-10s|%-20s|%-20s|%-10d|%-10d|\n",
                       i + 1,
                       products[i].productId,
                       products[i].categoryName,
                       products[i].productName,
                       products[i].quantity,
                       products[i].price);
                found = 1;
            }
        }

        if (!found) {
            printf("Khong tim thay san pham nao!\n");
        }
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");
    }


    void sortProductByPrice() {
        if (productCount == 0) {
            printf("\nDanh sach san pham trong!\n");
            return;
        }

        int choice;
        printf("\n*** SAP XEP SAN PHAM THEO GIA ***\n");
        printf("1. Tang dan (Gia thap -> cao)\n");
        printf("2. Giam dan (Gia cao -> thap)\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        if (choice != 1 && choice != 2) {
            printf("\nLua chon khong hop le!\n");
            return;
        }

        for (int i = 0; i < productCount - 1; i++) {
            for (int j = i + 1; j < productCount; j++) {
                if ((choice == 1 && products[i].price > products[j].price) ||
                    (choice == 2 && products[i].price < products[j].price)) {
                    Product temp = products[i];
                    products[i] = products[j];
                    products[j] = temp;
                    }
            }
        }

        printf("\nDanh sach san pham da duoc sap xep thanh cong!\n");
        showAllProducts();
    }


    void filterProducts() {
    int choice;
    printf("\n*** LOC SAN PHAM ***\n");
    printf("1. Loc theo danh muc\n");
    printf("2. Loc theo khoang gia\n");
    printf("0. Quay lai\n");
    printf("Nhap lua chon: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {

        if (categoryCount == 0) {
            printf("Chua co danh muc nao de loc!\n");
            return;
        }

        printf("\n--- Chon danh muc ban muon loc ---\n");
        for (int i = 0; i < categoryCount; i++) {
            printf("[%d] %s\n", i + 1, categories[i].categoryName);
        }
        printf("------------------------------------\n");

        int categorySelection;
        printf("Nhap so tuong ung voi danh muc: ");
        scanf("%d", &categorySelection);

        if (categorySelection < 1 || categorySelection > categoryCount) {
            printf("Lua chon khong hop le!\n");
            return;
        }

        char selectedCategoryId[10];
        strcpy(selectedCategoryId, categories[categorySelection - 1].categoryId);

        int found = 0;
        printf("\n*** SAN PHAM TRONG DANH MUC '%s' ***\n", categories[categorySelection - 1].categoryName);
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");
        printf("|STT|   Ma SP  |  Loai danh muc     |  Ten San Pham      | So Luong |   Gia    |\n");
        printf("|===|==========|====================|====================|==========|==========|\n");

        for (int i = 0; i < productCount; i++) {
            if (strcmp(products[i].categoryId, selectedCategoryId) == 0) {
                printf("|%-3d|%-10s|%-20s|%-20s|%-10d|%-10d|\n",
                       i + 1,
                       products[i].productId,
                       products[i].categoryName,
                       products[i].productName,
                       products[i].quantity,
                       products[i].price);
                found = 1;
            }
        }

        if (!found) {
            printf("Khong tim thay san pham nao trong danh muc nay!\n");
        }
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");

    } else if (choice == 2) {
        int minPrice, maxPrice;
        printf("Nhap gia bat dau: ");
        scanf("%d", &minPrice);
        printf("Nhap gia ket thuc: ");
        scanf("%d", &maxPrice);

        if (minPrice > maxPrice) {
            printf("Khoang gia khong hop le!\n");
            return;
        }

        int found = 0;
        printf("\n*** SAN PHAM TRONG KHOANG GIA %d - %d ***\n", minPrice, maxPrice);
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");
        printf("|STT|   Ma SP  |  Loai danh muc     |  Ten San Pham      | So Luong |   Gia    |\n");
        printf("|===|==========|====================|====================|==========|==========|\n");

        for (int i = 0; i < productCount; i++) {
            if (products[i].price >= minPrice && products[i].price <= maxPrice) {
                printf("|%-3d|%-10s|%-20s|%-20s|%-10d|%-10d|\n",
                       i + 1,
                       products[i].productId,
                       products[i].categoryName,
                       products[i].productName,
                       products[i].quantity,
                       products[i].price);
                found = 1;
            }
        }

        if (!found) {
            printf("Khong co san pham nao trong khoang gia nay!\n");
        }
        printf("|---|----------|--------------------|--------------------|----------|----------|\n");
    } else if (choice != 0) {
        printf("Lua chon khong hop le!\n");
    }
}

    void ProductMenu() {
        int choice;
        do {
            printf("\n*** QUAN LY SAN PHAM ***\n");
            printf("============================\n");
            printf("[1] Hien thi danh sach san pham\n");
            printf("[2] Them san pham\n");
            printf("[3] Sua thong tin san pham\n");
            printf("[4] Xoa san pham\n");
            printf("[5] Tim kiem san pham theo ten\n");
            printf("[6] Sap xep san pham theo gia tien\n");
            printf("[7] Loc san pham\n");
            printf("[0] Quay lai menu chinh\n");
            printf("============================\n");
            printf("Nhap lua chon: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: showAllProducts(); break;
                case 2: addNewProduct(); break;
                case 3: editProduct(); break;
                case 4: deleteProduct(); break;
                case 5: searchProductByName(); break;
                case 6: sortProductByPrice(); break;
                case 7: filterProducts(); break;
                case 0: printf("\nDang quay lai menu chinh...\n"); break;
                default: printf("Lua chon khong hop le! Thu lai.\n");
            }
        } while (choice != 0);
    }




    //======================================================================================================
    // Menu chính
    void menu() {
        int choice;
        checkPass();
        do {
            printf("\n*** MENU CHINH ***\n");
            printf("============================\n");
            printf("[1] Quan Ly Danh Muc\n");
            printf("[2] Quan Ly San Pham\n");
            printf("[0] Thoat Chuong Trinh\n");
            printf("============================\n");
            printf("Nhap lua chon: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: categoryMenu(); break;
                case 2: ProductMenu();break;
                case 0: printf("\nExiting program...\n"); break;
                default: printf("Lua chon khong hop le! Thu lai.\n");
            }
        } while (choice != 0);
    }
    void adminMenu() {
        int choice;
        printf("\n*** MENU ***\n");
        printf("============================\n");
        printf("[1] ADMIN\n");
        printf("[2] USER\n");
        printf("[3] Exit the Program\n");
        printf("============================\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1: menu(); break;
            case 2: printf("Da vao user"); break;
            case 3: printf("\nExiting program...\n"); break;
        }
    }

    int main() {
        adminMenu();
        return 0;
    }
