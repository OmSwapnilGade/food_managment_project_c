#include<stdio.h>
#include<string.h>

#define RESTAURANT_LIST 10
#define RESTAURANT_NAME 30
#define RESTAURANT_ADDRESS 50 
#define FOOD_NAME 30
#define USER_NAME 30
#define USER_ADDRESS 50
#define USER_PHONE 11
#define MENU_LIST 10
#define MAX_ORDER 20
#define AREA_RESTAURANT 50
#define DELIVERY_TIME_h 1
#define DELIVERY_TIME_m 0

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

struct time{
    int hour;
    int minute;
};

struct menu{
    char foodItem[FOOD_NAME];
    float foodPrice;
    struct time serviceTime;
    char name[RESTAURANT_NAME];
    char address[RESTAURANT_ADDRESS];
};

struct orderedFood{
    char foodItem[FOOD_NAME];
    int quantity;
};

struct user{
    char user_name[USER_NAME];
    char user_address[USER_ADDRESS];
    char user_phone[USER_PHONE];
};

struct orderList{
    struct time orderTime;
    struct user userDetails;
    struct orderedFood orderList[MENU_LIST];
    struct time deliveryTime;
};

struct restaurant{
    char name[RESTAURANT_NAME];
    char address[RESTAURANT_ADDRESS];
    struct menu itemOfTheDay;
    char area[AREA_RESTAURANT];
    int g_m;  //number of generic menu food items;
    int s_m;  //number of special menu food items;
    struct menu generic_menu[MENU_LIST];
    struct menu special_menu[MENU_LIST]; 
    struct orderList presentOrders[MAX_ORDER];
    int totalOrders;   
};


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


struct restaurant List[RESTAURANT_LIST];

void initiailiseRestaurantList(struct restaurant List[]){
    for(int i =0; i<RESTAURANT_LIST; i++){
        List[i].name[0] ='\0';
        List[i].address[0] ='\0';
        List[i].area[0] ='\0';
        List[i].itemOfTheDay.foodItem[0] ='\0';
        List[i].itemOfTheDay.foodPrice =0;
        List[i].itemOfTheDay.serviceTime.hour= 0;  
        List[i].itemOfTheDay.serviceTime.minute= 0;
        for(int j =0; j<MENU_LIST; j++){
            List[i].generic_menu[j].foodItem[0] ='\0';
            List[i].generic_menu[j].foodPrice =0;
            List[i].generic_menu[j].serviceTime.hour =0;
            List[i].generic_menu[j].serviceTime.minute= 0;
            List[i].generic_menu[j].name[0] ='\0';
            List[i].generic_menu[j].address[0] ='\0';
        }
        for(int j =0; j<MENU_LIST; j++){
            List[i].special_menu[j].foodItem[0] ='\0';
            List[i].special_menu[j].foodPrice =0;
            List[i].special_menu[j].serviceTime.hour=0;
            List[i].special_menu[j].serviceTime.minute=0;
        }
        for(int j =0; j<MAX_ORDER; j++){
            List[i].presentOrders[j].userDetails.user_name[0] ='\0';
            List[i].presentOrders[j].userDetails.user_address[0] ='\0';
            List[i].presentOrders[j].userDetails.user_phone[0] ='\0';
            for(int k =0; k<MENU_LIST; k++){
                List[i].presentOrders[j].orderList[k].foodItem[0] ='\0';
                List[i].presentOrders[j].orderList[k].quantity = 0;
            }
        }
        List[i].g_m = 0;
        List[i].s_m = 0;
        List[i].totalOrders = 0;
    }
}

void addFoodItem(struct menu *m1){
    printf("ENTER THE NAME OF THE FOOD ITEM \n");
    scanf(" %[^\n]",m1->foodItem);
    printf("ENTER THE PRICE OF THE FOOD ITEM\n");
    scanf("%f",&m1->foodPrice);
    printf("ENTER THE SERVICE TIME OF THE FOOD ITEM \n");
    scanf("%d %d",&m1->serviceTime.hour,&m1->serviceTime.minute);
    printf("FOOD ITEM HAS BEEN ADDED SUCCESSFULLY \n");
    printf("----------------------------------------------------------------\n");
    
}

void addRestaurant(struct restaurant *r1, struct restaurant List[],int index){
    printf("ENTER THE NAME OF THE RESTAURANT\n");
    scanf(" %[^\n]", r1->name);
    printf("ENTER THE ADDRESS OF THE RESTAURANT\n");
    scanf(" %[^\n]",r1->address);
    printf("ENTER THE AREA OF THE RESTAURANT \n");
    scanf(" %[^\n]", r1->area);
    r1->g_m =0;
    r1->s_m = 0;
    r1->totalOrders =0;
    int n=0;
    do{
        printf("----------------------------------------------------------------\n");
        printf("[1] IF YOU WANT TO ADD FOOD ITEM TO THE GENERIC MENU FOR THIS RESTAURANT \n");
        printf("[2] IF YOU WANT TO ADD FOOD ITEM TO THE SPECIAL MENU FOR THIS RESTAURANT \n");
        printf("[3] IF YOU ARE DONE ADDING FOOD ITEMS\n");
        printf("----------------------------------------------------------------\n");
        printf("ENTER-->> ");
        scanf("%d",&n);
        if(n==1){
            if(r1->g_m>=MENU_LIST){
                printf("THE GENERIC FOOD MENU IS FULL. NO MORE FOOD ITEMS CAN BE ADDED. \n");
            }
            else{
                int flag=0;
                addFoodItem(&r1->generic_menu[r1->g_m]);
                strcpy(r1->generic_menu[r1->g_m].name, r1->name);
                strcpy(r1->generic_menu[r1->g_m].address, r1->address);
                r1->g_m++;
                for(int i =r1->g_m-1; i>0 && flag==0;i--){
                    int p=strcmp(r1->generic_menu[i].foodItem, r1->generic_menu[i-1].foodItem);
                    if(p<0){
                        struct menu temp=r1->generic_menu[i];
                        r1->generic_menu[i]=r1->generic_menu[i-1];
                        r1->generic_menu[i-1]=temp;
                    }
                    else{
                        flag=1;
                    }
                } 
            }
        }
        else if(n==2){
            if(r1->s_m>=MENU_LIST){
                printf("THE SPECIAL FOOD MENU IS FULL. NO MORE FOOD ITEMS CAN BE ADDED.\n");
            }
            else{
                int flag=0;
                addFoodItem(&r1->special_menu[r1->s_m]);
                strcpy(r1->special_menu[r1->s_m].name,r1->name);
                strcpy(r1->special_menu[r1->s_m].address,r1->address);
                r1->s_m++;
                for(int i=r1->s_m-1; i>0 && flag==0; i--){
                    int p=strcmp(r1->special_menu[i].foodItem,r1->special_menu[i-1].foodItem);
                    if(p<0){
                        struct menu temp=r1->special_menu[i];
                        r1->special_menu[i]=r1->special_menu[i-1];
                        r1->special_menu[i-1]=temp;
                    }
                    else{
                        flag=1;
                    }
                }
            }
        }
        else if(n!=3){
            printf("PLEASE ENTER A VALID NUMBER \n");
        }
    }
    while(n!=3);
    List[index] = *r1;
    int flag = 0;
    for(int i=index; i>0 && flag==0; i--){
        int p=strcmp(List[i].name,List[i-1].name);
        if(p<0){
            struct restaurant temp =List[i];
            List[i]=List[i-1];
            List[i-1]=temp;
        }
        else if(p==0){
            int q = strcmp(List[i].address,List[i-1].address);
            if(q<0){
                struct restaurant temp = List[i];
                List[i] = List[i-1];
                List[i-1] = temp;
            }
            else{
                flag = 1;
            }
        }
        else{
            flag=1;
        }
    }
}

int searchRestaurant(struct restaurant List[], char name[], char address[], int size){
    int start = 0;
    int end = size-1;
    int mid;
    int index = -1;
    int flag = 0;
    while(start<=end && flag==0){
        mid = start + (end-start)/2;
        if(strcmp(List[mid].name, name)==0){
            if(strcmp(List[mid].address, address)==0){
                index = mid;
                flag= 1;
            }
            else if(strcmp(List[mid].address, address)>0){
                end = mid-1;
            }
            else{
                start = mid+1;
            }
        }
        else if(strcmp(List[mid].name, name)>0){
            end = mid-1;
        }
        else{
            start = mid+1;
        }
    }
    return index;
}

void mergeSelf(struct menu arr[], int l, int n, int m,struct menu extra[]){
    int i = l;
    int j = m+1;
    int k = 0;
    while(i<=m && j<=n){
        if(arr[i].foodPrice<arr[j].foodPrice){
            extra[k++] = arr[i++];
        }
        else{
            extra[k++] = arr[j++];
        }
    }
    while(i<=m){  
        extra[k++] = arr[i++];
    }
    while(j<=n){
        extra[k++] = arr[j++];
    }
    for(i=l; i<=n; i++){
        arr[i] = extra[i-l];
    }
}

void mergeSort(struct menu arr[], int start, int end){
    if(start < end){
        int mid = start+(end-start)/2;
        mergeSort(arr,start,mid);
        mergeSort(arr,mid+1,end);
        struct menu extra[end-start+1];
        mergeSelf(arr,start,end,mid,extra);
    }
} 

void addItemOfTheDay(struct restaurant *r1){

    printf("ENTER THE DETAILS OF THE ITEM OF THE DAY \n");
    scanf(" %[^\n]", r1->itemOfTheDay.foodItem);
    printf("ENTER THE PRICE OF THE ITEM OF THE DAY \n");
    scanf(" %f", &r1->itemOfTheDay.foodPrice);
    printf("ENTER THE SERVICE TIME FOR THE ITEM OF THE DAY\n");
    scanf("%d %d", &r1->itemOfTheDay.serviceTime.hour, &r1->itemOfTheDay.serviceTime.minute);
    printf("ITEM OF THE DAY HAS BEEN ADDED SUCCESSFULLY\n");
    printf("----------------------------------------------------------------\n");

}

void mergeSelfForItemOfTheDay(struct restaurant arr[],int l,int n,int m,struct restaurant extra[]){
    int i=l;
    int j=m+1;
    int k=0;
    while(i<=m && j<=n){
        if(arr[i].itemOfTheDay.foodPrice<arr[j].itemOfTheDay.foodPrice){
            extra[k++] = arr[i++];
        }
        else{
            extra[k++] = arr[j++];
        }
    }
    while(i<=m){
        extra[k++] = arr[i++];
    }
    while(j<=n){
        extra[k++] = arr[j++];
    }
    for(i=l; i<=n; i++){
        arr[i] = extra[i-l];
    }
}

void mergeSortForItemOfTheDay(struct restaurant arr[],int start,int end){
    if(start < end){
        int mid = start+ (end-start)/2;
        mergeSortForItemOfTheDay(arr,start,mid);
        mergeSortForItemOfTheDay(arr, mid+1, end);
        struct restaurant extra[end-start+1];
        mergeSelfForItemOfTheDay(arr,start,end,mid,extra);
    }
}

int searchFoodItem(struct menu arr[], int size, char food_name[]){
    int start = 0;
    int end = size-1;
    int flag = 0;
    int index = -1;
    while(start<=end && flag==0){
        int mid = start+ (end-start)/2;
        if(strcmp(arr[mid].foodItem,food_name)==0){
            index =mid;
            flag=1;
        }
        else if(strcmp(arr[mid].foodItem,food_name)<0){
            start=mid+1;
        }
        else{
            end=mid-1;
        }
    }
    return index;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void getMinTime(char food_name[], int quantity, struct restaurant List[], int currSize){
    int minTime_h = 100;
    int minTime_m = 61;
    int index = -1;
    for(int i =0; i<currSize; i++){
        int start = 0;
        int end = List[i].g_m-1;
        int flag = 0;
        while(start<=end && flag==0){
            int mid = start+ (end-start)/2;
            if(strcmp(List[i].generic_menu[mid].foodItem,food_name)==0){
                int temp_h=List[i].generic_menu[mid].serviceTime.hour;
                int temp_m=List[i].generic_menu[mid].serviceTime.minute;
                if(temp_h<minTime_h ||(temp_h==minTime_h && temp_m<minTime_m)){
                    minTime_h = temp_h;
                    minTime_m = temp_m;
                    index = i;
                    flag=1;
                }
            }
            else if(strcmp(List[i].generic_menu[mid].foodItem,food_name)<0){
                start=mid+1;
            }
            else{
                end=mid-1;
            }
        }
        start=0;
        end=List[i].s_m-1;
        flag=0;
        while(start<=end && flag==0){
            int mid = start + (end-start)/2;
            if(strcmp(List[i].special_menu[mid].foodItem,food_name)==0){
                int temp_h = List[i].special_menu[mid].serviceTime.hour;
                int temp_m = List[i].special_menu[mid].serviceTime.minute;
                if(temp_h<minTime_h || (temp_h==minTime_h && temp_m<minTime_m)){
                    minTime_h = temp_h;
                    minTime_m = temp_m;
                    index = i;
                    flag = 1;
                }
            }
            else if(strcmp(List[i].special_menu[mid].foodItem,food_name)<0){
                start = mid+1;
            }
            else{
                end = mid-1;
            }
        }
    }
    if(index==-1){
        printf("\n");
        printf("----------------------------------------------------------------\n");
        printf("INCORRECT INFORMATION\n");
        printf("----------------------------------------------------------------\n");
    }
    else{
        printf("\n");
        printf("----------------------------------------------------------------\n");
        printf("RESTAURANT NAME-> %s\n",List[index].name);
        printf("RESTAURANT ADDRESS-> %s\n",List[index].address);
        minTime_h = minTime_h*quantity;
        minTime_m = minTime_m*quantity;
        minTime_h = minTime_h + DELIVERY_TIME_h;
        minTime_m = minTime_m + DELIVERY_TIME_m;
        minTime_h = minTime_h + minTime_m/60;
        minTime_m = minTime_m%60;
        printf("DELIVERY TIME -> %d HOURS AND %d MINUTES\n",minTime_h,minTime_m);
        printf("----------------------------------------------------------------\n");
    }
}

void getItemAvailability(char food_name[], struct restaurant List[], int currSize){
    int flag = 0;
    for(int i =0; i<currSize && flag==0; i++){
        int start = 0;
        int end = List[i].g_m-1;
        while(start<=end && flag==0){
            int mid = start + (end-start)/2;
            if(strcmp(List[i].generic_menu[mid].foodItem,food_name)==0){
                printf("Restaurant Name is -> %s and price is %.2f\n",List[i].name,List[i].generic_menu[mid].foodPrice);
                flag = 1;
            }
            else if(strcmp(List[i].generic_menu[mid].foodItem,food_name)<0){
                start = mid+1;
            }
            else{
                end = mid-1;
            }
        }
        start =0;
        end = List[i].s_m-1;
        while(start<=end && flag==0){
            int mid = start +(end-start)/2;
            if(strcmp(List[i].special_menu[mid].foodItem,food_name)==0){
                printf("----------------------------------------------------------------\n");
                printf("\n");
                printf("RESTAURANT NAME -> %s AND PRICE -> %.2f\n",List[i].name,List[i].special_menu[mid].foodPrice);
                printf("----------------------------------------------------------------\n");
                flag = 1;
            }
            else if(strcmp(List[i].special_menu[mid].foodItem,food_name)<0){
                start =mid+1;
            }
            else{
                end =mid-1;
            }
        } 
    }
    if(flag==0){
        printf("\n");
        printf("----------------------------------------------------------------\n");
        printf("NO RESTAURANT HAS THIS FOOD ITEM\n");
        printf("----------------------------------------------------------------\n");
    }
}

void getItemInSortedOrderNaming(struct restaurant List[], char name[], char address[], int currSize){
    int index = searchRestaurant(List, name, address, currSize);
    printf("\n");
    if(index==-1){
        printf("\n");
        printf("----------------------------------------------------------------\n");
        printf("INCORRECT INFORMATION. PLEASE ENTER CORRECT INFORMATION.\n");
        printf("----------------------------------------------------------------\n");
    }
    else{
        int l=0;
        int m=0;
        int k=0;
        printf("----------------------------------------------------------------\n");
        printf("\nDETAILS OF FOOD MENU IN SORTED ORDER  -->\n");
        while(l<List[index].g_m && m<List[index].s_m){
            if(strcmp(List[index].generic_menu[l].foodItem,List[index].special_menu[m].foodItem)<0){
                printf("{%d} %s\n",k+1, List[index].generic_menu[l].foodItem);
                l++;
                k++;
            }
            else{
                printf("{%d} %s\n",k+1,List[index].special_menu[m].foodItem);
                m++;
                k++;
            }
        }
        while(l<List[index].g_m){
            printf("{%d} %s\n",k+1, List[index].generic_menu[l].foodItem);
            l++;
            k++;
        }
        while(m<List[index].s_m){
            printf("{%d} %s\n",k+1,List[index].special_menu[m].foodItem);
            m++;
            k++; 
        }
        printf("----------------------------------------------------------------\n");
    }
}

void getItemInSortedOrderPrice(struct restaurant List[], char name[], char address[], int currSize){
    int index=searchRestaurant(List,name,address,currSize);
    printf("\n");
    if(index==-1){
        printf("----------------------------------------------------------------\n");
        printf("INCORRECT INFORMATION. PLEASE ENTER CORRECT INFORMATION.\n");
        printf("----------------------------------------------------------------\n");
    }
    else{
        struct menu temp[List[index].g_m];
        for(int i =0; i<List[index].g_m; i++){
            temp[i] = List[index].generic_menu[i];
        }
        mergeSort(temp, 0, List[index].g_m-1);
        struct menu temp1[List[index].s_m];
        for(int i =0; i<List[index].s_m; i++){
            temp1[i] = List[index].special_menu[i];
        }
        mergeSort(temp1, 0, List[index].s_m-1);
        int l = 0;
        int m = 0;
        int k =0;
        printf("----------------------------------------------------------------\n");
        printf("\nDETAILS OF FOOD MENU IN SORTED ORDER BASED ON PRICE -->\n");
        while(l<List[index].g_m && m<List[index].s_m){
            if(temp[l].foodPrice<temp1[m].foodPrice){
                printf("{%d} %s AND PRICE IS %.2f\n",k+1, temp[l].foodItem,temp[l].foodPrice);
                l++;
                k++;
            }
            else{
                printf("{%d} %s AND PRICE IS %.2f\n",k+1,temp1[m].foodItem,temp1[m].foodPrice);
                m++;
                k++;
            }
        }
        while(l<List[index].g_m){
            printf("{%d} %s AND PRICE IS %.2f\n",k+1, temp[l].foodItem,temp[l].foodPrice);
            l++;
            k++;
        }
        while(m<List[index].s_m){
            printf("{%d} %s AND PRICE IS %.2f\n",k+1, temp1[m].foodItem,temp1[m].foodPrice);
            m++;
            k++; 
        }
        printf("----------------------------------------------------------------\n");
    }
}
    
void getItemInSortedOrderArea(struct restaurant List[],char area[],int currSize){
    printf("\n");
    int found = 0;
    printf("----------------------------------------------------------------\n");
    printf("DETAILS OF FOOD MENU IN SORTED ORDER FOR RESTAURANT IN AREA %s-->\n",area);
    for(int i =0; i<currSize; i++){
        if(strcmp(List[i].area, area)==0){
            printf("\nFOOD MENU OF RESTAURANT NAME-> %s\n",List[i].name);
            getItemInSortedOrderNaming(List, List[i].name, List[i].address, currSize);
            found = 1;
        }
    }
    if(found==0){
        printf("NO RESTAURANT IS PRESENT IN THIS AREA\n");
    }
    printf("----------------------------------------------------------------\n");
}
    
void getItemOfTheDayInSortedOrder(struct restaurant temp[], int size){
    printf("\n");
    printf("----------------------------------------------------------------\n");
    printf("LIST OF ITEM OF THE DAY SORTED ACCORDING TO NAMES\n");
    for(int i =0; i<size; i++){
        printf("{%d} %s\n",i+1,temp[i].itemOfTheDay.foodItem);
        printf("OF THE RESTAURANT NAME-> %s AND ADDRESS-> %s\n",temp[i].name, temp[i].address);
    }
    printf("\n");
    printf("----------------------------------------------------------------\n");
    printf("\nLIST OF ITEM OF THE DAY SORTED ACCORDING TO PRICES\n");
    struct restaurant temp1[RESTAURANT_LIST];
    for(int i =0; i<size; i++){
        temp1[i] = temp[i];
    }
    mergeSortForItemOfTheDay(temp1, 0, size-1);
    for(int i =0; i<size; i++){
        printf("\n{%d} %s and price is %.2f\n",i+1,temp1[i].itemOfTheDay.foodItem,temp1[i].itemOfTheDay.foodPrice);
        printf("OF THE RESTAURANT NAME-> %s AND ADDRESS-> %s\n",temp1[i].name, temp1[i].address);
    }
    printf("----------------------------------------------------------------\n");
}
    
void placeOrder(struct restaurant List[], int size){
    printf("\n");
    printf("ENTER THE NAME OF THE RESTAURANT\n");
    char name[RESTAURANT_NAME];
    scanf(" %[^\n]",name);
    printf("ENTER THE ADDRESS OF THE RESTAURANT\n");
    char address[RESTAURANT_ADDRESS];
    scanf(" %[^\n]",address);
    int index = searchRestaurant(List, name, address, size);
    if(index==-1){
        printf("-------------------------------------------------------------\n");
        printf("INCORRECT INFORMATION. THE RESTAURANT PROFILE DOES NOT EXIST.\n");
        printf("-------------------------------------------------------------\n");
    }
    else{
        printf("-------------------------------------------------------------\n");
        struct orderList order;
        printf("ENTER THE NAME OF THE USER\n");
        scanf(" %[^\n]",order.userDetails.user_name);
        printf("ENTER THE ADDRESS OF THE USER\n");
        scanf(" %[^\n]",order.userDetails.user_address);
        printf("ENTER THE PHONE NUMBER OF THE USER\n");
        scanf(" %[^\n]",order.userDetails.user_phone);
        printf("ENTER THE NUMBER OF FOOD ITEMS IN THE ORDER\n");
        int o;
        int found = 0;
        scanf("%d",&o);
        int totalTime_h = 0;
        int totalTime_m = 0;
        float totalPrice = 0.0;
        for(int i =0; i<o; i++){
            int flag = 0;
            printf("\nENTER THE NAME OF FOOD ITEM\n");
            scanf(" %[^\n]",order.orderList[i].foodItem);
            printf("ENTER THE QUANTITY\n");
            scanf("%d",&order.orderList[i].quantity);
            int index2 = searchFoodItem(List[index].generic_menu, List[index].g_m, order.orderList[i].foodItem);
            if(index2!=-1){
                totalTime_h = totalTime_h + List[index].generic_menu[index2].serviceTime.hour*(order.orderList[i].quantity);
                totalTime_m = totalTime_m + List[index].generic_menu[index2].serviceTime.minute*(order.orderList[i].quantity);
                totalPrice = totalPrice + List[index].generic_menu[index2].foodPrice*(order.orderList[i].quantity);
                found = 1;
                flag = 1;
            }
            if(flag == 0){
                index2 = searchFoodItem(List[index].special_menu, List[index].s_m, order.orderList[i].foodItem);
                if(index2!=-1){
                    totalTime_h = totalTime_h + List[index].special_menu[index2].serviceTime.hour*(order.orderList[i].quantity);
                    totalTime_m = totalTime_m + List[index].special_menu[index2].serviceTime.minute*(order.orderList[i].quantity);
                    totalPrice = totalPrice + List[index].special_menu[index2].foodPrice*(order.orderList[i].quantity);
                    found = 1;
                    flag = 1;
                }
            } 
            if(flag==0){
                printf("\n");
                printf("----------------------------------------------------------------\n");
                printf("INCORRECT INFORMATION. THE FOOD ITEM %s IS NOT AVAILABLE IN THIS RESTAURANT\n",order.orderList[i].foodItem);
                printf("PLEASE ENTER THE NEXT FOOD ITEM\n");
                printf("----------------------------------------------------------------\n");
            }
        }
        if(found==1){
            List[index].presentOrders[List[index].totalOrders] = order;
            printf("......YOUR ORDER HAS BEEN PLACED.......\n");
            List[index].totalOrders++;
            int orderID = List[index].totalOrders;
            printf("\n");
            printf("----------------------------------------------------------------\n");
            printf("YOUR ORDER ID IS %d\n", orderID);
            totalTime_h = totalTime_h + DELIVERY_TIME_h;
            totalTime_m = totalTime_m + DELIVERY_TIME_m;
            totalTime_h = totalTime_h + totalTime_m/60;
            totalTime_m = totalTime_m%60;
            printf("TOTAL PRICE OF YOUR ORDER IS %.2f\n",totalPrice);
            printf("ESTIMATED DELIVERY TIME IS %d HOURS AND %d MINUTES\n",totalTime_h,totalTime_m);
            printf("----------------------------------------------------------------\n");
        }
    }
}

void getAllSpecialItemsInSortedOrder(struct restaurant List[], int currentSize){
    struct menu temp[RESTAURANT_LIST*MENU_LIST];
    printf("\nPLEASE ADD THE RESTAURANT PROFILES FOR SPECIAL ITEMS\n");
    int p;
    int size = 0;
    do{
        printf("--------------------------------------------------------------\n");
        printf("[1] IF YOU WANT TO ADD RESTUARANT PROFILE\n");
        printf("[2] IF YOU ARE DONE ADDING PROFILES\n");
        printf("--------------------------------------------------------------\n");
        printf("ENTER-->>");
        scanf("%d",&p);
        if(p==1){
            printf("ENTER THE NAME OF RESTAURANT\n");
            char temp1[RESTAURANT_NAME];
            scanf(" %[^\n]",temp1);
            printf("ENTER THE ADDRESS OF RESTAURANT\n");
            char temp2[RESTAURANT_ADDRESS];
            scanf(" %[^\n]",temp2);
            int index = searchRestaurant(List, temp1, temp2, currentSize);
            if(index==-1){
                printf("-------------------------------------------------\n");
                printf("INCORRECT INFORMATION. THE RESTUARANT PROFILE DOES NOT EXIST.\n");
                printf("-------------------------------------------------\n");
            }
            else{
                for(int i =0; i<List[index].s_m; i++){
                    temp[size] = List[index].special_menu[i];
                    size++;
                    int flag = 0;
                    for(int j = size-1; j>0 && flag==0; j--){
                        int p = strcmp(temp[j].foodItem, temp[j-1].foodItem);
                        if(p<0){
                            struct menu temp3 = temp[j];
                            temp[j] = temp[j-1];
                            temp[j-1] = temp3;
                        }
                        else{
                            flag=1;
                        }
                    }
                }
            }
        } 
    }
    while(p!=2);
    printf("\n");
    printf("----------------------------------------------------------------\n");
    printf("\n");
    printf("ALL THE SPECIAL ITEMS IN SORTED ORDER ARE BASED ON NAMES->\n");
    for(int i =0; i<size; i++){
        printf("{%d} %s\n",i+1,temp[i].foodItem);
        printf("OF THE RESTAURANT NAME-------> %s AND ADDRESS-------> %s\n",temp[i].name, temp[i].address);
    }
    printf("----------------------------------------------------------------\n");
    printf("\n");
    printf("----------------------------------------------------------------\n");
    printf("ALL THE SPECIAL ITEMS IN SORTED ORDER ARE BASED ON PRICES->\n");
    struct menu temp1[size];
    for(int i =0; i<size; i++){
        temp1[i] = temp[i];
    }
    mergeSort(temp1, 0, size-1);
    for(int i =0; i<size; i++){
        printf("{%d} %s and price is %.2f\n",i+1,temp1[i].foodItem,temp1[i].foodPrice);
        printf("OF THE RESTAURANT NAME-------> %s AND ADDRESS-------> %s\n",temp1[i].name, temp1[i].address);
    }
    printf("----------------------------------------------------------------\n");
}
    
void getCommonItems(struct restaurant List[], int currentSize){
    struct restaurant temp[RESTAURANT_LIST];
    int check = 0;
    printf("PLEASE ADD THE RESTAURANT PROFILES FOR COMMON ITEMS\n");
    int p;
    int size = 0;  
    do{
        printf("\n--------------------------------------------------------------\n");
        printf("[1] IF YOU WANT TO ADD RESTUARANT PROFILE\n");
        printf("[2] IF YOU ARE DONE ADDING PROFILES\n");
        printf("--------------------------------------------------------------\n");
        printf("ENTER-->>");
        scanf("%d",&p);
        if(p==1){
            printf("ENTER THE NAME OF RESTAURANT\n");
            char temp1[RESTAURANT_NAME];
            scanf(" %[^\n]",temp1);
            printf("ENTER THE ADDRESS OF RESTAURANT\n");
            char temp2[RESTAURANT_ADDRESS];
            scanf(" %[^\n]",temp2);
            int index = searchRestaurant(List, temp1, temp2, currentSize);
            if(index==-1){
                printf("--------------------------------------------------------------\n");
                printf("INCORRECT INFORMATION. THE RESTUARANT PROFILE DOES NOT EXIST.\n");
                printf("--------------------------------------------------------------\n");
            }
            else{
                temp[size] = List[index];
                size++;
                
            }
        } 
    }
    while(p!=2);
    if(size==0){
        printf("--------------------------------------------------------------\n");
        printf("NO RESTAURANT PROFILE HAS BEEN ADDED\n");
        printf("--------------------------------------------------------------\n");
    }
    else{
        for(int i =0; i<temp[0].g_m; i++){ 
            int index = -1;
            int count = 0;
            for(int j =1; j<size; j++){
                index = searchFoodItem(temp[j].generic_menu, temp[j].g_m, temp[0].generic_menu[i].foodItem);
                if(index!=-1){
                    count++;
                }
            }
            for(int k =1; k<size; k++){
                index = searchFoodItem(temp[k].special_menu, temp[k].s_m, temp[0].generic_menu[i].foodItem);
                if(index!=-1){
                    count++;
                }
            }
            if(count==size-1){
                printf("\n---------------------------------------------------------------\n");
                printf("%s IS A COMMON ITEM IN ALL RESTAURANTS\n",temp[0].generic_menu[i].foodItem);
                printf("THE PRICES OF THIS FOOD ITEM IN DIFFERENT RESTAURANTS ARE->\n");
                check = 1;
                for(int k =0; k<size; k++){
                    int index1 = searchFoodItem(temp[k].generic_menu, temp[k].g_m, temp[0].generic_menu[i].foodItem);
                    if(index1!=-1){
                        printf("RESTAURANT NAME IS -> %s AND PRICE IS %.2f\n",temp[k].name,temp[k].generic_menu[index1].foodPrice);
                    }
                    else{
                        int index2 = searchFoodItem(temp[k].special_menu, temp[k].s_m, temp[0].generic_menu[i].foodItem);
                        if(index2!=-1){
                            printf("RESTAURANT NAME IS -> %s AND PRICE IS %.2f\n",temp[k].name,temp[k].special_menu[index2].foodPrice);
                        }
                    }  
                }
            }
            printf("---------------------------------------------------------------\n");
        }
        for(int i =0; i<temp[0].s_m; i++){
            int count = 0;
            int index = -1;
            for(int j =1; j<size; j++){
                index = searchFoodItem(temp[j].generic_menu, temp[j].g_m, temp[0].special_menu[i].foodItem);
                if(index!=-1){
                    count++;
                }
            }
            for(int k =1; k<size; k++){
                index = searchFoodItem(temp[k].special_menu, temp[k].s_m, temp[0].special_menu[i].foodItem);
                if(index!=-1){
                    count++;
                }
            }
            if(count==size-1){
                printf("---------------------------------------------------------------\n");
                printf("%s IS A COMMON ITEM IN ALL RESTAURANTS\n",temp[0].special_menu[i].foodItem);
                printf("THE PRICES OF THIS FOOD ITEM IN DIFFERENT RESTAURANTS ARE->\n");
                check = 1;
                for(int k =0; k<size; k++){
                    int index1 = searchFoodItem(temp[k].generic_menu, temp[k].g_m, temp[0].special_menu[i].foodItem);
                    if(index1!=-1){
                        printf("RESTAURANT NAME IS -> %s AND PRICE IS %.2f\n",temp[k].name,temp[k].generic_menu[index1].foodPrice);
                    }
                    else{
                        int index2 = searchFoodItem(temp[k].special_menu, temp[k].s_m, temp[0].special_menu[i].foodItem);
                        if(index2!=-1){
                            printf("RESTAURANT NAME IS->%s AND PRICE IS %.2f\n",temp[k].name,temp[k].special_menu[index2].foodPrice);
                        }
                    }
                }
                printf("---------------------------------------------------------------\n");
            }  
        }
    }
    if(check==0){
        printf("---------------------------------------------------------------\n");
        printf("THERE IS NO COMMON ITEM IN ALL THE RESTAURANTS\n");
        printf("---------------------------------------------------------------\n");
    }
}

void getallUniqueItems(struct restaurant List[], int currentSize){
    struct restaurant temp[RESTAURANT_LIST];
    printf("PLEASE KEEP ADDING THE RESTAURANT PROFILES FOR UNIQUE ITEMS\n");
    int p;
    int size = 0;  
    do{
        printf("\n--------------------------------------------------------------\n");
        printf("[1] IF YOU WANT TO ADD RESTUARANT PROFILE\n");
        printf("[2] IF YOU ARE DONE ADDING PROFILES\n");
        printf("--------------------------------------------------------------\n");
        printf("ENTER-->>");
        scanf("%d",&p);
        if(p==1){
            printf("ENTER THE NAME OF RESTAURANT\n");
            char temp1[RESTAURANT_NAME]; 
            scanf(" %[^\n]",temp1);
            printf("ENTER THE ADDRESS OF RESTAURANT\n");
            char temp2[RESTAURANT_ADDRESS];
            scanf(" %[^\n]",temp2);
            int index = searchRestaurant(List, temp1, temp2, currentSize);
            if(index==-1){
                printf("--------------------------------------------------------------\n");
                printf("INCORRECT INFORMATION. THE RESTUARANT PROFILE DOES NOT EXIST.\n");
                printf("--------------------------------------------------------------\n");
            }
            else{
                temp[size] = List[index];
                size++;
            }
        } 
    }
    while(p!=2);
    for(int i =0; i<size; i++){
        for(int j =0; j<temp[i].g_m; j++){
            int count = 0;
            for(int k =0; k<size; k++){
                if(k!=i){
                    int flag = 0;
                    int start = 0;
                    int end = temp[k].g_m-1;
                    while(start<=end && flag==0){
                        int mid = start + (end-start)/2;
                        if(strcmp(temp[k].generic_menu[mid].foodItem,temp[i].generic_menu[j].foodItem)==0){
                            count++;
                            flag=1;
                        }
                        else if(strcmp(temp[k].generic_menu[mid].foodItem,temp[i].generic_menu[j].foodItem)<0){
                            start = mid+1;
                        }
                        else{
                            end = mid-1;
                        }
                    }
                }
            }
            for(int k =0; k<size; k++){
                if(k!=i){
                    int flag = 0;
                    int start = 0;
                    int end = temp[k].s_m-1;
                    while(start<=end && flag==0){
                        int mid = start + (end-start)/2;
                        if(strcmp(temp[k].special_menu[mid].foodItem,temp[i].generic_menu[j].foodItem)==0){
                            count++;
                            flag=1;
                        }
                        else if(strcmp(temp[k].special_menu[mid].foodItem,temp[i].generic_menu[j].foodItem)<0){
                            start = mid+1;
                        }
                        else{
                            end = mid-1;
                        }
                    }
                }
            }
            if(count==0){
                printf("%s --->IS UNIQUE ITEM IN ---->%s AND ADDRESS IS ----->%s\n",temp[i].generic_menu[j].foodItem, temp[i].name, temp[i].address);
            }
        }
        for(int j =0; j<temp[i].s_m; j++){
            int count = 0;
            for(int k =0; k<size; k++){
                if(k!=i){
                    int flag = 0;
                    int start = 0;
                    int end = temp[k].g_m-1;
                    while(start<=end && flag==0){
                        int mid = start + (end-start)/2;
                        if(strcmp(temp[k].generic_menu[mid].foodItem,temp[i].special_menu[j].foodItem)==0){
                            count++;
                            flag=1;
                        }
                        else if(strcmp(temp[k].generic_menu[mid].foodItem,temp[i].special_menu[j].foodItem)<0){
                            start = mid+1;
                        }
                        else{
                            end = mid-1;
                        }
                    }
                }
            }
            for(int k =0; k<size; k++){
                if(k!=i){
                    int flag = 0;
                    int start = 0;
                    int end = temp[k].s_m-1;
                    while(start<=end && flag==0){
                        int mid = start + (end-start)/2;
                        if(strcmp(temp[k].special_menu[mid].foodItem,temp[i].special_menu[j].foodItem)==0){
                            count++;
                            flag=1;
                        }
                        else if(strcmp(temp[k].special_menu[mid].foodItem,temp[i].special_menu[j].foodItem)<0){
                            start = mid+1;
                        }
                        else{
                            end = mid-1;
                        }
                    }
                }
            }
            if(count==0){
                printf("%s --->IS UNIQUE ITEM IN ---->%s AND ADDRESS IS ----->%s\n",temp[i].special_menu[j].foodItem, temp[i].name, temp[i].address);
            }
        }
    }
}

void deleteRestaurant(struct restaurant List[], char name[], char address[], int *currSize){
    int index = searchRestaurant(List, name, address, *currSize);
    if(index==-1){
        printf("--------------------------------------------------------------\n");
        printf("INCORRECT INFORMATION. THE RESTUARANT PROFILE DOES NOT EXIST.\n");
        printf("--------------------------------------------------------------\n");
    }
    else{
        for(int i =index; i<*currSize-1; i++){
            List[i] = List[i+1];
        }
        List[*currSize-1].name[0] ='\0';
        List[*currSize-1].address[0] ='\0';
        List[*currSize-1].area[0] ='\0';
        List[*currSize-1].itemOfTheDay.foodItem[0] ='\0';
        List[*currSize-1].itemOfTheDay.foodPrice =0;
        List[*currSize-1].itemOfTheDay.serviceTime.hour= 0;  
        List[*currSize-1].itemOfTheDay.serviceTime.minute= 0;
        for(int j =0; j<MENU_LIST; j++){
            List[*currSize-1].generic_menu[j].foodItem[0] ='\0';
            List[*currSize-1].generic_menu[j].foodPrice =0;
            List[*currSize-1].generic_menu[j].serviceTime.hour =0;
            List[*currSize-1].generic_menu[j].serviceTime.minute= 0;
            List[*currSize-1].generic_menu[j].name[0] ='\0';
            List[*currSize-1].generic_menu[j].address[0] ='\0';
        }
        for(int j =0; j<MENU_LIST; j++){
            List[*currSize-1].special_menu[j].foodItem[0] ='\0';
            List[*currSize-1].special_menu[j].foodPrice =0;
            List[*currSize-1].special_menu[j].serviceTime.hour=0;
            List[*currSize-1].special_menu[j].serviceTime.minute=0;
        }
        for(int j =0; j<MAX_ORDER; j++){
            List[*currSize-1].presentOrders[j].userDetails.user_name[0] ='\0';
            List[*currSize-1].presentOrders[j].userDetails.user_address[0] ='\0';
            List[*currSize-1].presentOrders[j].userDetails.user_phone[0] ='\0';
            for(int k =0; k<MENU_LIST; k++){
                List[*currSize-1].presentOrders[j].orderList[k].foodItem[0] ='\0';
                List[*currSize-1].presentOrders[j].orderList[k].quantity = 0;
            }
        }
        List[*currSize-1].g_m = 0;
        List[*currSize-1].s_m = 0;
        List[*currSize-1].totalOrders = 0;
        (*currSize)--;
        printf("RESTAURANT PROFILE HAS BEEN DELETED SUCCESSFULLY\n");

    }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


int main(){
    initiailiseRestaurantList(List);
    //I HAVE MYSELF ADDED SOME OF THE RESTAURANTS IN THE LIST FOR TRIAL OF THE FUNCTION,
    //STILL WE CAN ADD MORE RESTAURANTS AND FOOD ITEMS;

    /////////////////////////////////////////
    //First Restaurant

    strcpy(List[0].name,"Taj Hotel");
    strcpy(List[0].address,"VNIT");
    strcpy(List[0].area,"Mumbai");

    List[0].g_m = 3;
    strcpy(List[0].generic_menu[0].foodItem,"Chicken");
    List[0].generic_menu[0].foodPrice=200.00;
    List[0].generic_menu[0].serviceTime.hour =0;
    List[0].generic_menu[0].serviceTime.minute =20;
    strcpy(List[0].generic_menu[0].name,List[0].name);
    strcpy(List[0].generic_menu[0].address,List[0].address);

    strcpy(List[0].generic_menu[1].foodItem,"Dal Tadka");
    List[0].generic_menu[1].foodPrice =100.0;
    List[0].generic_menu[1].serviceTime.hour =0;
    List[0].generic_menu[1].serviceTime.minute =15;
    strcpy(List[0].generic_menu[1].name,List[0].name);
    strcpy(List[0].generic_menu[1].address,List[0].address);

    strcpy(List[0].generic_menu[2].foodItem,"Naan");
    List[0].generic_menu[2].foodPrice =20.0;
    List[0].generic_menu[2].serviceTime.hour =0;
    List[0].generic_menu[2].serviceTime.minute =10;
    strcpy(List[0].generic_menu[2].name,List[0].name);
    strcpy(List[0].generic_menu[2].address,List[0].address);

    List[0].s_m = 2;
    strcpy(List[0].special_menu[0].foodItem,"Paneer Butter Masala");
    List[0].special_menu[0].foodPrice =150.00;
    List[0].special_menu[0].serviceTime.hour =0;
    List[0].special_menu[0].serviceTime.minute =25;
    strcpy(List[0].special_menu[0].name, List[0].name);
    strcpy(List[0].special_menu[0].address, List[0].address);

    strcpy(List[0].special_menu[1].foodItem,"Paneer Tikka");
    List[0].special_menu[1].foodPrice =200.0;
    List[0].special_menu[1].serviceTime.hour =0;
    List[0].special_menu[1].serviceTime.minute =20;
    strcpy(List[0].special_menu[1].name, List[0].name);
    strcpy(List[0].special_menu[1].address, List[0].address);


    List[0].itemOfTheDay = List[0].generic_menu[2];

    ////////////////////////////////////////////
    //Second Restaurant

    strcpy(List[1].name,"The Lalit");
    strcpy(List[1].address,"VNIT");
    strcpy(List[1].area,"Delhi");

    List[1].g_m = 2;
    strcpy(List[1].generic_menu[0].foodItem,"Chicken Tikka");
    List[1].generic_menu[0].foodPrice = 300.00;
    List[1].generic_menu[0].serviceTime.hour = 0;
    List[1].generic_menu[0].serviceTime.minute = 15;
    strcpy(List[1].generic_menu[0].name, List[1].name);
    strcpy(List[1].generic_menu[0].address, List[1].address);

    strcpy(List[1].generic_menu[1].foodItem,"Mutton");
    List[1].generic_menu[1].foodPrice = 500.00;
    List[1].generic_menu[1].serviceTime.hour = 0;
    List[1].generic_menu[1].serviceTime.minute = 20;
    strcpy(List[1].generic_menu[1].name, List[1].name);
    strcpy(List[1].generic_menu[1].address, List[1].address);

    List[1].s_m = 1;
    strcpy(List[1].special_menu[0].foodItem,"Naan");
    List[1].special_menu[0].foodPrice = 30.00;
    List[1].special_menu[0].serviceTime.hour = 0; 
    List[1].special_menu[0].serviceTime.minute = 5;
    strcpy(List[1].special_menu[0].name, List[1].name);
    strcpy(List[1].special_menu[0].address, List[1].address);

    List[1].itemOfTheDay = List[1].generic_menu[0];

    /////////////////////////////////////////////////////////
    //Third Restaurant

    strcpy(List[2].name,"The Pune Hyatt");
    strcpy(List[2].address,"VNIT");   
    strcpy(List[2].area,"Pune");

    List[2].g_m = 3;
    strcpy(List[2].generic_menu[0].foodItem,"Chole Bhature");
    List[2].generic_menu[0].foodPrice = 300.00;
    List[2].generic_menu[0].serviceTime.hour = 0;
    List[2].generic_menu[0].serviceTime.minute = 10;
    strcpy(List[2].generic_menu[0].name, List[2].name);
    strcpy(List[2].generic_menu[0].address, List[2].address);

    strcpy(List[2].generic_menu[1].foodItem,"Masala Dosa");
    List[2].generic_menu[1].foodPrice = 100.00;
    List[2].generic_menu[1].serviceTime.hour = 0;
    List[2].generic_menu[1].serviceTime.minute = 15;
    strcpy(List[2].generic_menu[1].name, List[2].name);
    strcpy(List[2].generic_menu[1].address, List[2].address);

    strcpy(List[2].generic_menu[2].foodItem,"Vada Pav");
    List[2].generic_menu[2].foodPrice = 30.00;
    List[2].generic_menu[2].serviceTime.hour = 0;
    List[2].generic_menu[2].serviceTime.minute = 5;
    strcpy(List[2].generic_menu[2].name, List[2].name);
    strcpy(List[2].generic_menu[2].address, List[2].address);

    List[2].s_m = 2;
    strcpy(List[2].special_menu[0].foodItem,"Idli Sambar");
    List[2].special_menu[0].foodPrice = 100.00;
    List[2].special_menu[0].serviceTime.hour = 0;
    List[2].special_menu[0].serviceTime.minute = 10;
    strcpy(List[2].special_menu[0].name, List[2].name);
    strcpy(List[2].special_menu[0].address, List[2].address);

    strcpy(List[2].special_menu[1].foodItem,"Rava Upma");
    List[2].special_menu[1].foodPrice = 80.00;
    List[2].special_menu[1].serviceTime.hour = 0;
    List[2].special_menu[1].serviceTime.minute = 15;
    strcpy(List[2].special_menu[1].name, List[2].name);
    strcpy(List[2].special_menu[1].address, List[2].address);

    List[2].itemOfTheDay = List[2].generic_menu[2];

    /////////////////////////////////////////////////////////

    int currentSize = 3;

    printf("--------------------------------------------------------------------");
    printf("\n");
    printf("\n<<<<<<<<<<<  WELCOME TO ONLINE FOOD MANAGEMENT SYSTEM  >>>>>>>>>>>>\n");
    printf("\n");
    printf("--------------------------------------------------------------------\n");
    int n;
    do{
        printf("----------------------------------------------------------------\n");
        printf("CHOOSE YOUR GATEWAY\n");
        printf("ENTER THE INDEX NUMBER FROM THE FOLLOWING -->\n");
        printf("\n");
        printf("[1] RESTAURANT ADMIN PROFILE\n");
        printf("[2] CUSTOMER PROFILE\n");
        printf("[3] EXIT\n");
        printf("----------------------------------------------------------------\n");
        printf("ENTER-->>");
        scanf("%d",&n);
        if(n==1){
            int m;
            do{
                printf("---------------------------------------------------------------\n");
                printf("ENTER THE INDEX NUMBER FROM THE FOLLOWING[RESTAURANT ADMIN PROFILE]->\n");
                printf("\n");
                printf("[1] ADD NEW RESTUARANT\n");
                printf("[2] UPDATE FOOD MENU ITEM FOR A RESTAURANT\n");
                printf("[3] ADD ITEM OF THE DAY FOR A RESTAURANT\n");
                printf("[4] DELETE A RESTAURANT\n");
                printf("[5] EXIT\n");
                printf("---------------------------------------------------------------\n");
                printf("ENTER-->>");
                scanf("%d",&m);
                if(m==1){
                    if(currentSize==RESTAURANT_LIST){
                        printf("\nTHE RESTAURANT LIST IS FULL. YOU CANNOT ADD MORE RESTAURANTS.\n");
                    }
                    else{
                        addRestaurant(&List[currentSize],List,currentSize);
                        currentSize++;
                    }   
                }
                else if(m==2){
                    int m1;
                    printf("\nENTER THE INDEX NUMBER FROM THE FOLLOWING [FOOD MENU]->\n");
                    printf("---------------------------------------------------------------\n");    
                    printf("[1] GENERIC FOOD MENU\n");
                    printf("[2] SPECIAL FOOD MENU\n");
                    printf("---------------------------------------------------------------\n");
                    printf("ENTER-->>");
                    scanf("%d",&m1);
                    printf("\nENTER THE NAME OF RESTAURANT\n");
                    char temp[RESTAURANT_NAME];
                    scanf(" %[^\n]",temp);
                    printf("ENTER THE ADDRESS OF RESTAURANT\n");
                    char temp1[RESTAURANT_ADDRESS];
                    scanf(" %[^\n]",temp1);
                    int index = searchRestaurant(List,temp,temp1,currentSize);
                    if(index==-1){
                        printf("\nINCORRECT INFORMATION\n");
                        printf("TRY AGAIN\n");
                        printf("\n");
                    }
                    else if(m1==1){
                        printf("PLEASE ENTER THE DETAILS\n");
                        if(List[index].g_m < MENU_LIST){
                            addFoodItem(&List[index].generic_menu[List[index].g_m]);
                        }
                        else{
                            printf("\nTHE GENERIC FOOD MENU IS FULL. YOU CANNOT ADD MORE.\n");
                        }
                        //INSERTION SORT
                        int flag = 0;
                        List[index].g_m ++;
                        for(int i = List[index].g_m-1; i>0 && flag==0; i--){
                            int p = strcmp(List[index].generic_menu[i].foodItem,List[index].generic_menu[i-1].foodItem);
                            if(p<0){
                                struct menu temp = List[index].generic_menu[i];
                                List[index].generic_menu[i] = List[index].generic_menu[i-1];
                                List[index].generic_menu[i-1] = temp;
                            }
                            else{
                                flag=1;
                            }
                        } 
                        strcpy(List[index].generic_menu[List[index].g_m-1].name,List[index].name);
                        strcpy(List[index].generic_menu[List[index].g_m-1].address,List[index].address);   
                    }
                    else if(m1==2){
                        printf("PLEASE ENTER THE DETAILS\n");
                        if(List[index].s_m < MENU_LIST){
                            addFoodItem(&List[index].special_menu[List[index].s_m]);
                        }
                        else{
                            printf("\nTHE SPECIAL FOOD MENU IS FULL. YOU CANNOT ADD MORE.\n");
                        }
                        //INSERTION SORT
                        int flag = 0;
                        List[index].s_m ++;
                        for(int i = List[index].s_m-1;i>0 && flag==0;i--){
                            int p = strcmp(List[index].special_menu[i].foodItem,List[index].special_menu[i-1].foodItem);
                            if(p<0){
                                struct menu temp = List[index].special_menu[i];
                                List[index].special_menu[i] = List[index].special_menu[i-1];
                                List[index].special_menu[i-1] = temp;
                            }
                            else{
                                flag=1;
                            }
                        } 
                        strcpy(List[index].special_menu[List[index].s_m-1].name,List[index].name);
                        strcpy(List[index].special_menu[List[index].s_m-1].address,List[index].address);
                    }
                }
                else if(m==3){
                    printf("ENTER THE NAME OF RESTAURANT\n");
                    char temp[RESTAURANT_NAME];
                    scanf(" %[^\n]",temp);
                    printf("ENTER THE ADDRESS OF RESTAURANT\n");
                    char temp1[RESTAURANT_ADDRESS];
                    scanf(" %[^\n]",temp1);
                    int index = searchRestaurant(List,temp,temp1,currentSize);
                    if(index==-1){
                        printf("\nINCORRECT INFORMATION. THE RESTUARANT PROFILE DOES NOT EXIST.\n");
                    }
                    else{
                        printf("\nPLEASE ENTER THE DETAILS\n");
                        addItemOfTheDay(&List[index]);
                    }
                }
                else if(m==4){
                    printf("ENTER THE NAME OF RESTAURANT\n");
                    char temp[RESTAURANT_NAME];
                    scanf(" %[^\n]",temp);
                    printf("ENTER THE ADDRESS OF RESTAURANT\n");
                    char temp1[RESTAURANT_ADDRESS];
                    scanf(" %[^\n]",temp1);
                    deleteRestaurant(List,temp,temp1,&currentSize);
                }
            }
            while(m!=5);
        }
        else if(n==2){
            int m;
            do{
                printf("\nENTER THE INDEX NUMBER FROM THE FOLLOWING [CUSTOMER PROFILE]->\n");
                printf("\n");
                printf("---------------------------------------------------------------\n");
                printf("[1] GET MINIMUM TIME\n");
                printf("[2] CHECK ITEM AVALABILITY\n");
                printf("[3] PLACE ORDER\n");
                printf("[4] GET ITEM LIST IN SORTED ORDER BASED ON NAME\n");
                printf("[5] GET ITEM LIST IN SORTED ORDER BASED ON PRICE\n");
                printf("[6] GET ITEM LIST IN SORTED ORDER FOR RESTAURANT IN SPECIFIC AREA\n");
                printf("[7] GET SPECIAL ITEM LIST IN SORTED ORDER BY NAME\n");
                printf("[8] GET ITEM OF THE DAY IN SORTED ORDER\n");
                printf("[9] GET COMMON ITEMS\n");
                printf("[10] GET ALL UNIQUE ITEMS\n");
                printf("[11] EXIT\n");
                printf("---------------------------------------------------------------\n");
                printf("ENTER-->>");
                scanf("%d",&m);
                if(m==1){
                    printf("PLEASE ENTER THE NAME OF FOOD ITEM\n");
                    char temp[FOOD_NAME];
                    scanf(" %[^\n]",temp);
                    printf("PLEASE ENTER THE QUANTITY\n");
                    int quantity;
                    scanf("%d",&quantity);
                    getMinTime(temp,quantity,List,currentSize);
                }
                else if(m==2){
                    printf("\nPLEASE ENTER THE NAME OF FOOD ITEM\n");
                    char temp[FOOD_NAME];
                    scanf(" %[^\n]",temp);
                    getItemAvailability(temp,List,currentSize);
                }
                else if(m==3){
                    placeOrder(List,currentSize);
                }
                else if(m==4){
                    printf("\nPLEASE ENTER THE NAME OF RESTAURANT\n");
                    char temp[RESTAURANT_NAME];
                    scanf(" %[^\n]",temp);
                    printf("PLEASE ENTER THE ADDRESS OF RESTAURANT\n");
                    char temp1[RESTAURANT_ADDRESS];
                    scanf(" %[^\n]",temp1);
                    getItemInSortedOrderNaming(List,temp,temp1,currentSize);
                }
                else if(m==5){
                    printf("\nPLEASE ENTER THE NAME OF RESTAURANT\n");
                    char temp[RESTAURANT_NAME];
                    scanf(" %[^\n]",temp);
                    printf("\nPLEASE ENTER THE ADDRESS OF RESTAURANT\n");
                    char temp1[RESTAURANT_ADDRESS];
                    scanf(" %[^\n]",temp1);
                    getItemInSortedOrderPrice(List,temp,temp1,currentSize);
                }
                else if(m==6){
                    printf("\nPLEASE ENTER THE AREA\n");
                    char temp[AREA_RESTAURANT];
                    scanf(" %[^\n]",temp);
                    getItemInSortedOrderArea(List,temp,currentSize);
                }
                else if(m==7){
                     getAllSpecialItemsInSortedOrder(List,currentSize);    
                }
                else if(m==8){
                    struct restaurant temp[RESTAURANT_LIST];
                    printf("\nPLEASE ENTER THE AREA FOR LIST OF ITEM OF THE DAY FOR RESTUARANT\n");
                    char temp1[AREA_RESTAURANT];
                    scanf(" %[^\n]",temp1);
                    int size = 0;
                    for(int index = 0; index<currentSize; index++){
                        int p = strcmp(List[index].area,temp1);
                        if(p==0){
                            temp[size] = List[index];
                            size++;
                            int flag = 0;
                            for(int i = size-1; i>0 && flag==0; i--){
                                int p = strcmp(temp[i].itemOfTheDay.foodItem, temp[i-1].itemOfTheDay.foodItem);
                                if(p<0){
                                    struct restaurant extra = temp[i];
                                    temp[i] = temp[i-1];
                                    temp[i-1] = extra;
                                }
                                else{
                                    flag=1;
                                }
                            }
                        }
                    }
                    getItemOfTheDayInSortedOrder(temp,size);
                }
                else if(m==9){
                    getCommonItems(List,currentSize);
                }
                else if(m==10){
                    getallUniqueItems(List,currentSize);
                }
            }
            while(m!=11);
        }
        else if(n==3){ 
            printf("\nTHANK YOU FOR USING. PLEASE VISIT AGAIN.....\n");
            printf("-----------------------------XXXXX--------------------------------\n");
            printf("\n");
        }
        else{
            printf("\nINVALID ENTRY\n");
        }
    }
    while(n!=3);
} 