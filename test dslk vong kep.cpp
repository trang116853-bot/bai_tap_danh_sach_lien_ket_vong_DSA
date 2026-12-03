#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} CDList; 
/////////////////////////////////////
void initList(CDList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

/////////////////////////////////////
int emptyList(CDList L) {
    return (L.spt == 0);
}

/////////////////////////////////////
void insert_Head(CDList *L, Data x) {
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->next = pp;
        pp->prev = pp;
    } else {
        pp->next = L->pHead;
        pp->prev = L->pTail;
        L->pHead->prev = pp;
        L->pTail->next = pp;
        L->pHead = pp;
    }
    L->spt++;
}

/////////////////////////////////////
void insert_Tail(CDList *L, Data x) {
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->next = pp;
        pp->prev = pp;
    } else {
        pp->next = L->pHead;
        pp->prev = L->pTail;
        L->pTail->next = pp;
        L->pHead->prev = pp;
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
void insert_After(CDList *L, Node *q, Data x) {
    if (NULL == q) return;
    if (q == L->pTail) {
        insert_Tail(L, x);
        return;
    }
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->next = q->next;
    pp->prev = q;
    q->next->prev = pp;
    q->next = pp;
    L->spt++;
}

/////////////////////////////////////
void del_Head(CDList *L) {
    if (emptyList(*L)) return;
    Node *pp = L->pHead;
    if (L->pHead == L->pTail) {
        L->pHead = NULL;
        L->pTail = NULL;
    } else {
        L->pHead = pp->next;
        L->pHead->prev = L->pTail;
        L->pTail->next = L->pHead;
    }
    free(pp);
    L->spt--;
}

/////////////////////////////////////
void del_Tail(CDList *L) {
    if (emptyList(*L)) return;
    Node *pp = L->pTail;
    if (L->pHead == L->pTail) { 
        L->pHead = NULL;
        L->pTail = NULL;
    } else {
        L->pTail = pp->prev; 
        L->pTail->next = L->pHead;
        L->pHead->prev = L->pTail;
    }
    free(pp);
    L->spt--;
}

/////////////////////////////////////
void del_After(CDList *L, Node *q) {
    if (NULL == q || emptyList(*L) || L->pHead == L->pTail) return;
    Node *pp = q->next;
    if (pp == L->pHead) {
        del_Head(L);
        return;
    }
    if (pp == L->pTail) {
        del_Tail(L);
        return;
    }
    q->next = pp->next;
    pp->next->prev = q;
    free(pp);
    L->spt--;
}

/////////////////////////////////////
Node* search(CDList L, int ma) {
    if (emptyList(L)) return NULL;
    Node *pp = L.pHead;
    do {
        if (pp->infor.masv == ma)
            return pp;
        pp = pp->next;
    } while (pp != L.pHead);
    return NULL;
}

/////////////////////////////////////
void del_K(CDList *L, int k) {
    Node *p = search(*L, k);
    if (p == NULL) {
        printf("Khong tim thay ma sinh vien %d!\n", k);
        return;
    }
    if (p == L->pHead) {
        del_Head(L);
    } else if (p == L->pTail) {
        del_Tail(L);
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
        free(p);
        L->spt--;
    }
    printf("Da xoa sinh vien co ma %d!\n", k);
}

///////////////////////////////////////
void nhap(Data *x) {
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        scanf("%s", (x->hoten));
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void processList(CDList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    do {
        in(pp->infor);
        pp = pp->next;
    } while (pp != L.pHead);
}

void processListReverse(CDList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pTail;
    do {
        in(pp->infor);
        pp = pp->prev;
    } while (pp != L.pTail);
}

void traverse(CDList L){
	if (emptyList(L)) return;
	Node * pp = L.pHead;
	do{
		printf("%d - %s\n", pp->infor.masv, pp->infor.hoten);
		pp = pp->next;
	}while (pp != L.pHead);
}
/////////////////////////////////////////
int main() {
    CDList L;
    int kt = 0;
    Data x;
    int ma;
    Node *q;
    char xacnhan;
    initList(&L);
    do {
        printf("\nChuong trinh lam viec voi DSLK VONG KEP SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: Xoa nut dau trong danh sach");
        printf("\n5: Xoa nut cuoi trong danh sach");
        printf("\n6: Xoa nut o sau mot nut khac trong danh sach");
        printf("\n7: Xoa nut co khoa K trong danh sach");
        printf("\n8: Duyet nguoc ds (tu duoi len tren)");
        printf("\n9: Duyet xuoi ds (tu tren xuong duoi)");
        printf("\n10: Duyet ds(Ma sv - Ho ten)");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);
        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them\n");
                nhap(&x);
                if (x.masv > 0)
                    insert_Head(&L, x);
                break;
            case 2:
                printf("Nhap thong tin sv can them vao cuoi\n");
                nhap(&x);
                if (x.masv > 0)
                    insert_Tail(&L, x);
                break;
            case 3:
                printf("Nhap ma sv cua nut dung truoc: ");
                scanf("%d", &ma);
                q = search(L, ma);
                if (q != NULL) {
                    printf("Nhap thong tin sv can chen\n");
                    nhap(&x);
                    if (x.masv > 0)
                        insert_After(&L, q, x);
                } else {
                    printf("Khong tim thay ma sv %d!\n", ma);
                }
                break;
            case 4:
                if (emptyList(L)) {
                    printf("Danh sach rong!\n");
                } else {
                    printf("Ban co muon xoa sv dau ds (%s) khong? (y/n): ", L.pHead->infor.hoten);
                    scanf(" %c", &xacnhan);
                    if (xacnhan == 'y' || xacnhan == 'Y') {
                        del_Head(&L);
                        printf("Da xoa nut dau danh sach!\n");
                    }
                }
                break;
            case 5:
                if (emptyList(L)) {
                    printf("Danh sach rong!\n");
                } else {
                    del_Tail(&L);
                    printf("Da xoa nut cuoi danh sach!\n");
                }
                break;
            case 6:
                printf("Nhap ma sv cua nut dung truoc: ");
                scanf("%d", &ma);
                q = search(L, ma);
                if (q != NULL) {
                    if (L.pHead == L.pTail) {
                        printf("Danh sach chi co 1 phan tu, khong co nut khac phia sau de xoa!\n");
                    } else {
                        del_After(&L, q);
                        printf("Da xoa phan tu phia sau sinh vien co ma %d!\n", ma);
                    }
                } else {
                    printf("Khong tim thay ma sinh vien %d\n", ma);
                }
                break;
            case 7:
                printf("Nhap ma sv can xoa: ");
                scanf("%d", &ma);
                del_K(&L, ma);
                break;
            case 8:
                processListReverse(L);
                break;
            case 9:
                processList(L);
                break;
            case 10:
            	traverse(L);
            	break;
            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);
    return 0;
}
