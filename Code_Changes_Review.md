# أساس التعديلات والأكواد قبل وبعد

الأساس كان **نصوص ملفات المعامل و`Project Details`**، لكن للأمانة التعديلات تنقسم إلى:

1. **متطلبات مباشرة** من الملفات.
2. **إصلاحات لازمة لتحقيق R8 وR9** مثل منع فقدان الطلبات ومزامنة الحذف.
3. **تحسينات تنظيمية اختيارية** مثل Makefile وإعدادات VS Code؛ هذه ليست مطالب حرفية.

## أولًا: الأساس من ملفات التعليمات

| المرجع | المطلوب | التعديل المرتبط |
|---|---|---|
| **Lab 2، صفحات 8 و15–16 + R2** | Stack بعمليات `push/pop/top/isEmpty/isFull/size` | العمليات كانت موجودة؛ حسّنت الرسائل وأضفت الحذف المتزامن |
| **Lab 3، صفحة 4** | Queue فيها `Enqueue/Dequeue/isEmpty/isFull/Peek/getrear/size` | إضافة `getRear()` الناقصة |
| **Lab 3، صفحة 19 + R3/R8** | مثال Circular Queue ومعالجة السعة | تحويل الـQueue من Linear إلى Circular |
| **Lab 5، صفحة 4 + R6** | Linked List فيها Insert/Delete/Traversal/Display/Search/Sort | تعديل الترتيب إلى Bubble Sort فعلي بمقارنة العناصر المتجاورة |
| **Lab 6، صفحات 20–25 + R5** | BST search/insert/delete مع معالجة واضحة للـduplicates | إضافة رسالة duplicate؛ عمليات BST الأساسية كانت موجودة بالفعل |
| **Project Details، صفحة 3** | عرض current count/size وempty-state | إضافة `BST.count()` وتحسين System Status |
| **R8** | معالجة empty/full/invalid/duplicate | فحص الـStack قبل dequeue، وفحص الـQueue قبل Undo |
| **R9** | الحفاظ على اتساق السجلات بعد التعديلات | حذف الـID من Stack وQueue مع List وBST |
| **صفحات 3 و10 من Project Details** | Tests وReport يصفان التنفيذ الفعلي | تحديث الاختبارات والتقرير والصور القديمة غير المطابقة |

**ملاحظة مهمة:** `Stack.remove()` وخيار `13. Load Sample Data` ليسا مطلبين حرفيين باسميهما؛ أضفتهما لتحقيق التكامل وتسهيل الاختبار.

---

## الملفات الكاملة قبل وبعد

يمكنك فتح النص الكامل لكل ملف من هنا:

| الملف | قبل — ريبو عبد الرحمن | بعد — النسخة الحالية وقت كتابة هذه المراجعة |
|---|---|---|
| `Queue.h` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/Queue.h) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/Queue.h) |
| `Stack.h` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/Stack.h) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/Stack.h) |
| `LinkedList.h` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/LinkedList.h) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/LinkedList.h) |
| `BST.h` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/BST.h) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/BST.h) |
| `main.cpp` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/main.cpp) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/main.cpp) |
| `Streetlight.h` | [قبل](https://github.com/lbody1/Streetlight_Repair/blob/d476a67db76c7d88066df770af9fb803bf6f264f/Source_Code/Streetlight.h) | [بعد](https://github.com/Hamzafayad-eng/Data-Structures_Project/blob/5c0a8f852101ab66d4aefcff5aefdfc38112b3fb/Source_Code/Streetlight.h) |

`Streetlight.h` لم يتغير منطقيًا؛ أزلت فقط مسافة زائدة بعد أحد الـconstructors.

---

# أهم الأكواد قبل وبعد

## 1. تحويل Queue من Linear إلى Circular

### قبل

```cpp
int frontIndex;
int rearIndex;

bool isEmpty() const {
    return (frontIndex == -1 || frontIndex > rearIndex);
}

bool isFull() const {
    return rearIndex == 99;
}

int size() const {
    if (isEmpty()) return 0;
    return (rearIndex - frontIndex + 1);
}
```

وعند الإضافة والحذف:

```cpp
if (frontIndex == -1) frontIndex = 0;
rearIndex++;
poleIDs[rearIndex] = id;
issues[rearIndex] = issue;
```

```cpp
int id = poleIDs[frontIndex];
frontIndex++;

if (frontIndex > rearIndex) {
    frontIndex = -1;
    rearIndex = -1;
}
```

**المشكلة:** بعد وصول `rearIndex` إلى `99`، يعتبر الـQueue ممتلئًا حتى لو توجد أماكن فارغة في بدايته بسبب عمليات `dequeue`.

### بعد

```cpp
int frontIndex;
int rearIndex;
int itemCount;

bool isEmpty() const {
    return itemCount == 0;
}

bool isFull() const {
    return itemCount == 100;
}

int size() const {
    return itemCount;
}
```

```cpp
if (isEmpty()) {
    frontIndex = 0;
    rearIndex = 0;
} else {
    rearIndex = (rearIndex + 1) % 100;
}

poleIDs[rearIndex] = id;
issues[rearIndex] = issue;
itemCount++;
```

```cpp
int id = poleIDs[frontIndex];
itemCount--;

if (isEmpty()) {
    frontIndex = -1;
    rearIndex = -1;
} else {
    frontIndex = (frontIndex + 1) % 100;
}

return id;
```

الآن الأماكن المحررة تُستخدم مرة أخرى مع الحفاظ على FIFO.

---

## 2. إضافة `getRear()` المطلوبة في Lab 3

هذه العملية لم تكن موجودة قبل التعديل:

```cpp
int getRear() const {
    if (isEmpty()) return -1;
    return poleIDs[rearIndex];
}
```

وعرضها في `main.cpp`:

```cpp
cout << "Last Waiting (Queue Rear)   : Pole #"
     << queue.getRear() << "\n";
```

---

## 3. تعديل حذف عنصر من Queue

### قبل

```cpp
void remove(int id) {
    if (isEmpty()) return;

    int k = frontIndex;

    for (int i = frontIndex; i <= rearIndex; i++) {
        if (poleIDs[i] != id) {
            poleIDs[k] = poleIDs[i];
            issues[k] = issues[i];
            k++;
        }
    }

    rearIndex = k - 1;

    if (frontIndex > rearIndex) {
        frontIndex = -1;
        rearIndex = -1;
    }
}
```

هذا يعمل مع النطاق الخطي فقط.

### بعد

```cpp
void remove(int id) {
    int n = itemCount;

    for (int i = 0; i < n; i++) {
        std::string currIssue = issues[frontIndex];
        int currId = dequeue();

        if (currId != id) {
            enqueue(currId, currIssue);
        }
    }
}
```

الآن الحذف يحافظ على ترتيب FIFO حتى عندما تكون العناصر ملتفة داخل الـCircular Array.

---

## 4. تعديل Bubble Sort في Linked List

### قبل

```cpp
void sortByStreet() {
    if (head == NULL || head->next == NULL) return;

    for (ListNode* i = head; i != NULL; i = i->next) {
        for (ListNode* j = i->next; j != NULL; j = j->next) {
            if (i->data.street > j->data.street) {
                Streetlight temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    std::cout << "Inventory sorted by street name.\n";
    display();
}
```

هذا selection-style nested swapping، وليس الشكل التقليدي لـBubble Sort الذي يقارن كل عنصرين متجاورين.

### بعد

```cpp
void sortByStreet() {
    if (head == NULL) {
        std::cout << "Inventory is empty. Nothing to sort.\n";
        return;
    }

    bool swapped;

    do {
        swapped = false;
        ListNode* curr = head;

        while (curr->next != NULL) {
            if (curr->data.street > curr->next->data.street) {
                Streetlight temp = curr->data;
                curr->data = curr->next->data;
                curr->next->data = temp;
                swapped = true;
            }

            curr = curr->next;
        }
    } while (swapped);

    std::cout << "Inventory sorted alphabetically by street name.\n";
    display();
}
```

الفرق الأساسي:

```cpp
curr->data.street > curr->next->data.street
```

أي مقارنة **عنصرين متجاورين**، مع إيقاف مبكر إذا لم يحدث swapping.

---

## 5. إضافة الحذف المتزامن من Stack

لم تكن هذه الدالة موجودة:

```cpp
void remove(int id) {
    int k = 0;

    for (int i = 0; i <= topIndex; i++) {
        if (poleIDs[i] != id) {
            poleIDs[k] = poleIDs[i];
            techNames[k] = techNames[i];
            k++;
        }
    }

    topIndex = k - 1;
}
```

### الحذف في `main.cpp` قبل

```cpp
inventory.remove(id);
bst.remove(id);
queue.remove(id);

cout << "Pole #" << id << " deleted.\n";
```

### بعد

```cpp
inventory.remove(id);
bst.remove(id);
queue.remove(id);
stack.remove(id);

cout << "Pole #" << id << " deleted from system.\n";
```

**السبب:** قبل التعديل كان من الممكن حذف الـPole بينما يظل ID الخاص به موجودًا في repair history.

---

## 6. منع فقدان طلب عند امتلاء Stack

### قبل

```cpp
if (queue.isEmpty()) {
    cout << "No broken lights in queue.\n";
} else {
    int nextPole = queue.front();

    cout << "Repairing Pole #" << nextPole << "\n";
    cout << "Enter Technician Name: ";
    tech = readString();

    id = queue.dequeue();

    Streetlight* pole = inventory.search(id);

    if (pole != NULL) {
        pole->status = "Working";
    }

    stack.push(id, tech);
}
```

إذا كان الـStack ممتلئًا، يتم `dequeue` ثم يرفض `push`، فيختفي الطلب من الـQueue دون تسجيل الإصلاح.

### بعد

```cpp
if (queue.isEmpty()) {
    cout << "No broken lights in queue.\n";
} else if (stack.isFull()) {
    cout << "Repair stack is full! Undo a repair before continuing.\n";
} else {
    int nextPole = queue.front();

    cout << "Repairing Front Pole #" << nextPole << "\n";
    cout << "Enter Technician Name: ";
    tech = readString();

    id = queue.dequeue();

    Streetlight* pole = inventory.search(id);

    if (pole != NULL) {
        pole->status = "Working";
    }

    stack.push(id, tech);
}
```

---

## 7. حماية Undo من duplicate ومن امتلاء Queue

### قبل

```cpp
id = stack.pop();
Streetlight* pole = inventory.search(id);

if (pole != NULL) {
    pole->status = "Broken";
    queue.enqueue(id, "Reopened Repair");

    cout << "Undo complete: Pole #" << id
         << " marked broken and returned to queue.\n";
}
```

كان يتم `pop` قبل التأكد من إمكانية إعادة العنصر إلى الـQueue.

### بعد

```cpp
id = stack.peek();
Streetlight* pole = inventory.search(id);

if (pole == NULL) {
    stack.pop();

    cout << "Cannot undo: Pole #" << id
         << " was deleted from inventory.\n";
} else if (queue.contains(id)) {
    stack.pop();
    pole->status = "Broken";

    cout << "Pole #" << id
         << " is already in the repair queue; duplicate avoided.\n";
} else if (queue.isFull()) {
    cout << "Queue is full! Repair kept on stack; "
            "repair a waiting light first.\n";
} else {
    stack.pop();
    pole->status = "Broken";
    queue.enqueue(id, "Reopened Repair");

    cout << "Undo complete: Pole #" << id
         << " marked Broken and returned to queue.\n";
}
```

استخدمت `peek()` أولًا، ولا يتم `pop()` إلا عندما يكون التعامل مع العملية آمنًا.

---

## 8. إضافات BST

### معالجة duplicate برسالة واضحة

```cpp
} else {
    std::cout << "Duplicate Pole ID ignored in BST.\n";
}
```

### حساب عدد المفاتيح

```cpp
int countHelper(BSTNode* node) const {
    if (node == NULL) return 0;

    return 1
        + countHelper(node->left)
        + countHelper(node->right);
}
```

```cpp
int count() const {
    return countHelper(root);
}
```

السبب هو متطلب **current count/size** في `Project Details`.

---

## 9. بيانات البداية في `main.cpp`

### قبل

```cpp
inventory.insert(105, "Main Boulevard", "Working");
bst.insert(105);

inventory.insert(102, "Campus Avenue", "Working");
bst.insert(102);

inventory.insert(108, "Tahrir Square", "Working");
bst.insert(108);

inventory.insert(101, "University Road", "Working");
bst.insert(101);
```

هذا منع اختبار حالات empty structures عند تشغيل البرنامج.

### بعد

حُذفت الإضافة التلقائية، وأضيف خيار:

```cpp
cout << "13. Load Sample Data\n";
```

الذي يضيف بيانات العرض عند الحاجة، مع فحص الـIDs الموجودة وسعة الـQueue أولًا.

---

## التعديلات التي لم تكن مطلبًا حرفيًا

للتوضيح الكامل، هذه كانت قرارات تنظيمية مني وليست سطرًا مطلوبًا في PDF:

- إضافة `Makefile` و`build.sh` وإعدادات `.vscode`.
- إضافة خيار `Load Sample Data`.
- حذف `TEST` و`Report/Project_Report.md` وملفات الاختبار القديمة غير المطابقة.
- حذف `CS212_StreetlightRepair_StudentID.txt` من شجرة النسخة الحالية؛ ولم يكن ذلك ضروريًا لعمل الكود.
- تغيير بعض الرسائل والتعليقات والتنسيق دون تغيير وظيفي.

أما تعديلات **Circular Queue و`getRear` وBubble Sort وفحوصات السعة والحذف المتزامن وUndo** فهي مرتبطة مباشرة بالمتطلبات التقنية وحالات الاتساق الموضحة أعلاه.
