# Abdul-Azim Ibrahim Abdul-Azim Ibrahim Jabr — 200073612

## الدور المطلوب منه بالظبط

مسؤول عن **StreetlightList** داخل `LinkedList.h` لتخزين Full Streetlight Records باستخدام Singly Linked List.

المطلوب منه:

- `ListNode` يحتوي Streetlight record وNext pointer.
- Insert وDelete وSearch وTraversal.
- Count وEmpty check وDisplay.
- Search يرجع Pointer للسجل حتى تستطيع باقي العمليات تعديل Street/Status.
- Bubble Sort حسب Street.
- Destructor لتحرير كل Nodes.

ربط Add/Update/Delete/Sort بالـMenu يتم في `main.cpp` ضمن تكامل Hamza.

## مكان الشغل الرسمي

- **الملف التنفيذي:** [Source_Code/LinkedList.h](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/LinkedList.h)
- **Data model المستخدم:** [Source_Code/Streetlight.h](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/Streetlight.h)
- **Code screenshot:** [code_01_list_sort.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/code_01_list_sort.png)
- **Sort execution:** [exec_03_sort_delete_status.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/exec_03_sort_delete_status.png)

```text
CS212_Project_77_Streetlight_Repair_Desk/Source_Code/LinkedList.h
```

## كيف تم تنفيذ العمل

### 1. Insert وSearch

- Insert ينشئ Node جديدة. إذا كانت List فارغة تصبح Head؛ وإلا يمشي حتى آخر Node ويربط الجديدة في النهاية.
- Search يبدأ من Head ويقارن IDs. عند وجود ID يرجع `Streetlight*`؛ عند عدم وجوده يرجع NULL.
- هذا الـPointer يسمح لـUpdate Street ولـReport/Repair/Undo بتعديل Status دون نسخ السجل في مكان آخر.

### 2. Delete

- يعالج حالة حذف Head أولًا ويحرك Head إلى Next.
- في باقي الحالات يحتفظ بـPrevious وCurrent.
- عند إيجاد ID يربط Previous بالعقدة التالية ثم ينفذ `delete` للعقدة المطلوبة.
- `main.cpp` يستدعي أيضًا BST/Queue/Stack removal حتى يكون الحذف متزامنًا.

### 3. Display وCount والذاكرة

- Count وDisplay يستخدمان Traversal من Head إلى NULL.
- الـDestructor يحتفظ بـNext قبل حذف Current، ثم يتابع حتى لا يفقد باقي القائمة.

### 4. Bubble Sort

- يقارن `curr->data.street` باسم الشارع في العقدة التالية.
- عند وجود ترتيب خاطئ يبدل كائن `Streetlight` كاملًا.
- تبديل السجل كاملًا يحافظ على ارتباط ID وStreet وStatus.
- `swapped` يوقف الخوارزمية إذا لم يحدث Swap في Pass كاملة.

## الاختبارات التي تثبت الشغل

| Test | ما يثبته |
|---|---|
| TC-01 | أربعة Records تُعرض وCount=4 |
| TC-02 | Search pointer يسمح بتحديث Street إلى Zamalek Road |
| TC-04 | Empty Display وFinal Count=0 آمنان |
| TC-05 | Single Node يعمل ويُحذف |
| TC-09 | حذف Head/غيره يزيل Record مع باقي Structures |
| TC-10 | الترتيب=`Campus Avenue`, `Main Boulevard`, `Tahrir Square`, `Zamalek Road` والحقول متسقة |

Insert/Search/Delete/Count/Display هي **O(n)**. Bubble Sort هو **O(n²)** Average/Worst و**O(n)** Best، ومساحته الإضافية **O(1)**.

## ملف التسليم الفردي

[CS212_StreetlightRepair_200073612.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200073612.txt)

يرفع Abdul-Azim الـTXT الخاص به فقط على eLearning.
