/*一元多项式运算
【
问题描述】
设计一个一元多项式简单计算器。
【 实验要求】
（1）采用顺序表或链表等数据结构。
（2）输入并建立多项式。
（3）输出运算结果的多项式。
*/

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MAX_SIZE 100

typedef struct fx {
    double data[MAX_SIZE];
    int length;
} fx;

// 初始化
int initFx(fx *fx) {
    fx->length = 0;
    memset(fx->data, 0, sizeof(fx->data));
    return 0;
}

// 赋值
int assignFx(fx *fx, int length, double value[]) {
    fx->length = length;
    for (int i = 0; i < length; i++) {
        fx->data[i] = value[i];
    }
}

// 加法运算
int addFx(fx *fx1, fx *fx2, fx *result) {
    initFx(result);
    int judge = fx1->length >= fx2->length;
    if (judge) {
        int maxlength = fx1->length;
        int minlength = fx2->length;
        result->length = maxlength;
        for (int i = 0; i < minlength; i++) {
            result->data[i] = fx1->data[i] + fx2->data[i];
        }
        for (int i = minlength; i < maxlength; i++) {
            result->data[i] = fx1->data[i];
        }
    } else {
        int maxlength = fx2->length;
        int minlength = fx1->length;
        result->length = maxlength;
        for (int i = 0; i < minlength; i++) {
            result->data[i] = fx1->data[i] + fx2->data[i];
        }
        for (int i = minlength; i < maxlength; i++) {
            result->data[i] = fx2->data[i];
        }
    }
    return 0;
}

// 减法运算
int subFx(fx *fx1, fx *fx2, fx *result) {
    initFx(result);
    int judge = fx1->length >= fx2->length;
    if (judge) {
        int maxlength = fx1->length;
        int minlength = fx2->length;
        result->length = maxlength;
        for (int i = 0; i < minlength; i++) {
            result->data[i] = fx1->data[i] - fx2->data[i];
        }
        for (int i = minlength; i < maxlength; i++) {
            result->data[i] = fx1->data[i];
        }
    } else {
        int maxlength = fx2->length;
        int minlength = fx1->length;
        result->length = maxlength;
        for (int i = 0; i < minlength; i++) {
            result->data[i] = fx1->data[i] - fx2->data[i];
        }
        for (int i = minlength; i < maxlength; i++) {
            result->data[i] = -fx2->data[i];
        }
    }
    return 0;
}
// 乘法运算
int mulFx(fx *fx1, fx *fx2, fx *result) {
    initFx(result);
    if ((fx1->length-1)*(fx2->length-1)+1 > MAX_SIZE) return -1; // 超出最大长度
    result->length = (fx1->length-1)*(fx2->length-1)+1;
    for (int i = 0; i < fx1->length; i++) {
        for (int j = 0; j < fx2->length; j++) {
            result->data[i + j] += fx1->data[i] * fx2->data[j];
        }
    }
    return 0;
}
// 展示
int displayFx(fx *fx) {
    if (fx->length == 0) {
        printf("0\n");
        return 0;
    }
    if (fx->length == 1) {
        printf("%.1f\n", fx->data[0]);
        return 0;
    }
    for (int i = 0; i < fx->length; i++) {
        if (!(fabs(fx->data[i]) < 1e-9)) {
            if (i == 0) {
                printf("%.1f", fx->data[0]);
            } else {
                if (fx->data[i] < 0) {
                    printf("%.1fx^%d", fx->data[i], i);
                } else if (fx->data[i] > 0) {
                    printf("+%.1fx^%d", fx->data[i], i);
                }
            }
        }
    }
    printf("\n");
    return 0;
}

int main() {
    system("chcp 65001"); // 控制台UTF-8编码，防止中文乱码
    fx fx1;
    initFx(&fx1);
    displayFx(&fx1); // 定义，未赋值， 打印0
    assignFx(&fx1, 4, (double[]){3, 0, 2, 5}); // 3 + 0x + 2x^2 + 5x^3
    displayFx(&fx1); // 定义且赋值， 打印fx1

    fx fx2;
    initFx(&fx2);
    assignFx(&fx2, 3, (double[]){1, 4, 2}); // 1 + 4x + 2x^2
    displayFx(&fx2); // 打印fx2
    printf("加法\n");
    fx fx1addfx2;
    addFx(&fx1, &fx2, &fx1addfx2); // fx1addfx2 = fx1 + fx2
    displayFx(&fx1); // 打印fx1
    displayFx(&fx2); // 打印fx2
    displayFx(&fx1addfx2); // 打印fx1addfx2
    printf("减法\n");
    fx fx1subfx2;
    subFx(&fx1, &fx2, &fx1subfx2); // fx1subfx2 = fx1 + fx2
    displayFx(&fx1); // 打印fx1
    displayFx(&fx2); // 打印fx2
    displayFx(&fx1subfx2); // 打印fx1subfx2
    printf("乘法\n");
    fx fx1mulfx2;
    mulFx(&fx1, &fx2, &fx1mulfx2); // fx1mulfx2 = fx1 * fx2
    displayFx(&fx1); // 打印fx1
    displayFx(&fx2); // 打印fx2
    displayFx(&fx1mulfx2); // 打印fx1mulfx2
    return 0;
}
