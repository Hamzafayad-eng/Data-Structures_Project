# Abdelrahman Salah Ibrahim Abdelwahab — 200070046

## الدور المطلوب منه بالظبط

مسؤول عن **PoleBST** داخل `BST.h` كـIndex للـPole IDs الفريدة.

المطلوب منه:

- Node يحتوي ID وLeft/Right pointers.
- Insert مع Duplicate handling.
- Search بالاعتماد على خاصية BST.
- Delete للحالات: Leaf وOne child وTwo children.
- `findMin` لإيجاد Inorder successor.
- Inorder وPreorder وPostorder.
- Count وEmpty check وClear/Destructor.
- الحفاظ على عدم إدخال ID مكرر.

الـBST يخزن **IDs فقط**، أما Full Streetlight records فهي في Linked List. عرض السجل الكامل وربط Add/Delete بالـMenu جزء من `main.cpp`.

## مكان الشغل الرسمي

- **الملف التنفيذي:** [Source_Code/BST.h](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/BST.h)
- **Code screenshot:** [code_02_bst_delete.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/code_02_bst_delete.png)
- **Execution evidence:** [exec_01_inventory_bst.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/exec_01_inventory_bst.png)

```text
CS212_Project_77_Streetlight_Repair_Desk/Source_Code/BST.h
```

## كيف تم تنفيذ العمل

### 1. Insert وSearch

- إذا كان Node الحالي NULL عند Insert، يتم إنشاء Node جديد.
- القيمة الأصغر تذهب Left، والأكبر تذهب Right.
- عند تساوي ID لا تتم إضافة Node، وتظهر Duplicate message.
- Search يتبع نفس المسار حتى يجد ID أو يصل NULL.
- `main.cpp` يفحص Duplicate قبل إضافة Record إلى List وBST حتى لا يحدث Add جزئي.

### 2. Delete

- **Leaf أو One child:** يحتفظ بالطفل المناسب، يحذف Node، ويرجع الطفل لربطه بالأب.
- **Two children:** `findMin(node->right)` يجد أصغر ID في Right subtree، ثم تُنسخ قيمته ويُحذف successor من مكانه.

هذا يحافظ على خاصية: Left أصغر من Node وRight أكبر.

### 3. Traversals والذاكرة

- Inorder: Left → Node → Right، ولذلك يطبع IDs مرتبة.
- Preorder: Node → Left → Right.
- Postorder: Left → Right → Node.
- `countHelper` يزور جميع Nodes.
- `clearHelper` يحذف Children ثم Node لمنع Memory leak.

## الاختبارات التي تثبت الشغل

| Test | النتيجة التي تثبت الشغل |
|---|---|
| TC-01 | Inorder=`101 102 105 108`، Preorder=`105 102 101 108`، Postorder=`101 102 108 105` |
| TC-02 | Search يجد 101 ويرفض Missing 999 |
| TC-03 | Duplicate 101 مرفوض قبل الإدخال |
| TC-04 | Empty Traversals وCount=0 آمنة |
| TC-05 | Root-only 105 يُعرض ويُحذف دون Crash |
| TC-09 | Delete يزيل ID من BST مع باقي Structures |

التكلفة الصحيحة لـInsert/Search/Delete هي **O(h)**؛ Balanced BST يعطي Average O(log n)، وWorst case O(n). الـTraversals وCount هما **O(n)**.

## ملف التسليم الفردي

[CS212_StreetlightRepair_200070046.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200070046.txt)

يرفع Abdelrahman ملف الـTXT الخاص به فقط على eLearning.
