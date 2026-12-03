# مقارنة تبسيطات `main.cpp`

> هذا الملف للمراجعة فقط. التعديلات المقترحة غير مطبقة على `Source_Code/main.cpp`، ولا توجد أي عملية Commit أو Push مرتبطة بهذا الملف.

## الهدف

تقليل التكرار وتنظيم `main()` مع الحفاظ على:

- R7: Repeatable Menu والعمليات وExit.
- R8: Invalid/Empty/Duplicate/Full-capacity handling.
- R9: تزامن Linked List وBST وQueue وStack.
- نتائج الـ13 Test Cases والـDemo الحالي.

---

## 1. تبسيط إدخال البيانات الأولية

### الكود الأصلي

```cpp
// Initial sample data
inventory.insert(105, "Main Boulevard", "Working");
bst.insert(105);

inventory.insert(102, "Campus Avenue", "Working");
bst.insert(102);

inventory.insert(108, "Tahrir Square", "Working");
bst.insert(108);

inventory.insert(101, "University Road", "Working");
bst.insert(101);
```

### الكود المقترح

```cpp
// Initial sample data
const int ids[4] = {105, 102, 108, 101};
const string streets[4] = {
    "Main Boulevard",
    "Campus Avenue",
    "Tahrir Square",
    "University Road"
};

for (int i = 0; i < 4; i++) {
    inventory.insert(ids[i], streets[i], "Working");
    bst.insert(ids[i]);
}
```

### المقارنة

| البند | الأصلي | المقترح |
|---|---|---|
| عدد Records | 4 | 4 |
| ترتيب IDs | `105, 102, 108, 101` | `105, 102, 108, 101` |
| List insertion | لكل Record على حدة | داخل Loop |
| BST insertion | لكل ID على حدة | داخل نفس الـLoop |
| النتيجة | Root=`105` ونفس Traversals | Root=`105` ونفس Traversals |
| الأثر | تكرار أكثر | تكرار وأسطر أقل |

**مهم:** لا يجوز تغيير ترتيب الـIDs أو أسماء الشوارع إذا أردنا إبقاء الـTest Evidence الحالي مطابقًا.

---

## 2. نقل طباعة القائمة إلى `printMenu()`

### الجزء الأصلي داخل `main()`

```cpp
do {
    cout << "\n============================================\n";
    cout << "      STREETLIGHT REPAIR DESK (CS212)       \n";
    cout << "============================================\n";
    cout << "1.  Add New Pole\n";
    cout << "2.  Delete Pole\n";
    cout << "3.  Update Street Name\n";
    cout << "4.  Display Inventory (Linked List)\n";
    cout << "5.  Search Pole (BST)\n";
    cout << "6.  BST Traversals (Inorder, Preorder, Postorder)\n";
    cout << "7.  Report Broken Light (Enqueue)\n";
    cout << "8.  Repair Next Light (Dequeue -> Push to Stack)\n";
    cout << "9.  View Queue and Stack\n";
    cout << "10. Undo Last Repair (Pop -> Re-enqueue)\n";
    cout << "11. Sort Inventory by Street (Bubble Sort)\n";
    cout << "12. Display System Status\n";
    cout << "0.  Exit\n";
    cout << "Enter your choice: ";
    choice = readInt();

    // switch الحالي دون تغيير
} while (choice != 0);
```

### الكود المقترح

تضاف Function جديدة قبل `main()`:

```cpp
void printMenu() {
    cout << "\n============================================\n";
    cout << "      STREETLIGHT REPAIR DESK (CS212)       \n";
    cout << "============================================\n";
    cout << "1.  Add New Pole\n";
    cout << "2.  Delete Pole\n";
    cout << "3.  Update Street Name\n";
    cout << "4.  Display Inventory (Linked List)\n";
    cout << "5.  Search Pole (BST)\n";
    cout << "6.  BST Traversals (Inorder, Preorder, Postorder)\n";
    cout << "7.  Report Broken Light (Enqueue)\n";
    cout << "8.  Repair Next Light (Dequeue -> Push to Stack)\n";
    cout << "9.  View Queue and Stack\n";
    cout << "10. Undo Last Repair (Pop -> Re-enqueue)\n";
    cout << "11. Sort Inventory by Street (Bubble Sort)\n";
    cout << "12. Display System Status\n";
    cout << "0.  Exit\n";
}
```

ثم يصبح الجزء الموجود داخل `main()`:

```cpp
do {
    printMenu();
    cout << "Enter your choice: ";
    choice = readInt();

    // switch الحالي دون تغيير
} while (choice != 0);
```

### المقارنة

| البند | الأصلي | المقترح |
|---|---|---|
| مكان طباعة القائمة | داخل `main()` | داخل `printMenu()` |
| نص القائمة | كامل داخل Loop | النص نفسه داخل Function |
| عدد مرات العرض | مع كل Iteration | مع كل Iteration |
| قراءة الاختيار | `readInt()` | `readInt()` دون تغيير |
| إجمالي الأسطر | أقل قليلًا | قد يزيد قليلًا بسبب تعريف Function |
| طول `main()` | أطول | أقصر وأسهل في القراءة |

**الفائدة تنظيمية:** نقل الأسطر إلى Function وليس حذفها.

---

## 3. حذف المتغير المؤقت `nextPole`

### الكود الأصلي

```cpp
int nextPole = queue.front();
cout << "Repairing Pole #" << nextPole << "\n";
cout << "Enter Technician Name: ";
tech = readString();
id = queue.dequeue();
```

### الكود المقترح

```cpp
cout << "Repairing Pole #" << queue.front() << "\n";
cout << "Enter Technician Name: ";
tech = readString();
id = queue.dequeue();
```

### المقارنة

| البند | الأصلي | المقترح |
|---|---|---|
| قراءة أقدم Report للعرض | `nextPole = queue.front()` | `queue.front()` مباشرة |
| متغير إضافي | `nextPole` | لا يوجد |
| الحذف الفعلي من Queue | `id = queue.dequeue()` | `id = queue.dequeue()` |
| FIFO | لا يتغير | لا يتغير |
| Empty safety | فحص `isEmpty()` قبل الكود | يبقى كما هو |

**شرط السلامة:** يجب أن يبقى هذا الكود بعد فحص `queue.isEmpty()` وبعد فحص `stack.isFull()`، ولا يتم حذف أي منهما.

---

## 4. إزالة الأقواس من Cases البسيطة

### الكود الأصلي

```cpp
case 4: {
    inventory.display();
    break;
}
```

### الكود المقترح

```cpp
case 4:
    inventory.display();
    break;
```

### أمثلة أخرى مطبقة على نفس القاعدة

```cpp
case 9:
    queue.display();
    cout << "\n";
    stack.display();
    break;

case 11:
    inventory.sortByStreet();
    break;
```

### المقارنة

| البند | الأصلي | المقترح |
|---|---|---|
| Scope خاص لكل Case | موجود | يحذف فقط عند عدم الحاجة |
| Output | كما هو | كما هو |
| عدد الأسطر | أكثر | أقل |
| الوضوح والاتساق | Cases كلها بنفس الشكل | شكل مختلف بين Cases |

هذا تبسيط شكلي فقط. لا يطبق على Case يحتوي تعريف متغيرات مثل:

```cpp
Streetlight* pole = inventory.search(id);
```

إلا إذا كانت التعريفات داخل Scope داخلي مناسب يمنع مشاكل الـJump between cases.

---

## ما لا يتم تغييره في أي تبسيط

تبقى الأجزاء التالية كما هي:

```cpp
// Add: منع ID غير الموجب أو المكرر
if (id <= 0) {
    // ...
} else if (bst.search(id)) {
    // ...
}

// Report: منع Duplicate وFull Queue
else if (queue.contains(id)) {
    // ...
} else if (queue.isFull()) {
    // ...
}

// Repair: الفحص قبل Dequeue
if (queue.isEmpty()) {
    // ...
} else if (stack.isFull()) {
    // ...
}

// Undo: لا Pop إذا كانت Queue ممتلئة
else if (queue.isFull()) {
    // Repair kept on stack
}

// Delete المتزامن
inventory.remove(id);
bst.remove(id);
queue.remove(id);
stack.remove(id);
```

## النتيجة المتوقعة

| البند | الحالة بعد التبسيطات المقترحة |
|---|---|
| سلوك التطبيق | لا يتغير |
| R7 | محفوظ |
| R8 | محفوظ |
| R9 | محفوظ |
| BST Search وTraversals | محفوظة |
| FIFO Repair وLIFO Undo | محفوظان |
| Bubble Sort | محفوظ |
| الـ13 Test Cases | يجب إعادة تشغيلها للتأكيد، والمتوقع ألا تتغير نتائجها |
| Screenshots والتقرير | لا يحتاجان تغييرًا طالما بقي الـOutput مطابقًا |

## الترتيب المقترح عند التطبيق لاحقًا

1. أخذ نسخة احتياطية من `main.cpp`.
2. تطبيق Loop للبيانات الأولية.
3. إضافة `printMenu()` ونقل نصوص القائمة حرفيًا.
4. حذف `nextPole` فقط.
5. ترك أقواس الـCases أو تبسيط البسيط منها دون تعريفات.
6. Compile باستخدام C++11.
7. تشغيل `Tests/test_inputs.txt`.
8. إعادة الـ13 Test Cases ومقارنة النتائج قبل أي Commit أو Push.
