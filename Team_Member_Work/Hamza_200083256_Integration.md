# Hamza Abdelfattah Elazab Fayad — 200083256

## الدور المطلوب منه بالظبط

مسؤول عن `main.cpp` و**Integration** بين Structures في تطبيق واحد قابل للاستخدام.

المطلوب منه:

- Repeatable Menu من Add حتى Status وExit.
- قراءة آمنة للأرقام والنصوص.
- Initial sample data.
- Add/Delete/Update/Search/Display.
- Report Broken Light وRepair Next Light وUndo.
- الحفاظ على تزامن List/BST/Queue/Stack بعد كل تعديل.
- System Status وCounts.
- ربط Sort وTraversals بالـMenu.

العضو لا يستبدل عمل باقي الأعضاء: Structures نفسها موجودة في `Stack.h`, `Queue.h`, `BST.h`, `LinkedList.h`، و`main.cpp` يستدعي عملياتها.

## مكان الشغل الرسمي

- **الملف التنفيذي:** [Source_Code/main.cpp](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/main.cpp)
- **Integration screenshot:** [code_04_main_workflow.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/code_04_main_workflow.png)
- **Demo input:** [Tests/test_inputs.txt](../CS212_Project_77_Streetlight_Repair_Desk/Tests/test_inputs.txt)
- **Compile/Run:** [README.md](../CS212_Project_77_Streetlight_Repair_Desk/README.md)

```text
CS212_Project_77_Streetlight_Repair_Desk/Source_Code/main.cpp
```

## كيف تم تنفيذ العمل

### 1. الإنشاء والمدخلات

تم إنشاء Objects من:

```text
StreetlightList inventory
PoleBST bst
RepairQueue queue
RepairStack stack
```

ثم إضافة أربعة Sample poles إلى List وBST. `readInt()` يعالج Non-numeric input باستخدام `clear/ignore`، و`readString()` يستخدم `getline` لقراءة النصوص التي تحتوي مسافات.

### 2. CRUD والاتساق

- Add يفحص ID الموجب وعدم وجوده في BST قبل إدخال Record وID.
- Update يغير Street فقط، لذلك لا يفسد BST index.
- Search يستخدم BST أولًا ثم List لإظهار السجل الكامل.
- Delete يستدعي `inventory.remove`, `bst.remove`, `queue.remove`, `stack.remove` معًا.

### 3. Report وRepair وUndo

- Report يفحص Record وDuplicate Queue وFull Queue قبل تغيير Status وEnqueue.
- Repair يفحص Empty Queue ثم Full Stack **قبل Dequeue**، وبعدها يجعل Status=`Working` ويخزن Technician في Stack.
- Undo يستخدم `peek` أولًا. إذا كانت Queue ممتلئة يترك Repair على Stack؛ في الحالة الناجحة ينفذ Pop ويجعل Status=`Broken` ويضيف `Reopened Repair` إلى Queue.
- هذه الفحوصات تنفذ R8 وR9 وتمنع فقدان Reports أو Repairs.

### 4. باقي النظام

- Option 9 يعرض Queue وStack.
- Option 11 يستدعي Bubble Sort.
- Option 12 يعرض List/BST counts وQueue/Stack sizes.
- Option 0 يخرج بأمان، والـMenu يتكرر لباقي الاختيارات.

## الاختبارات التي تثبت الشغل

| Test | ما يثبته |
|---|---|
| TC-01/02 | CRUD وSearch وUpdate وCounts |
| TC-03 | Input validation والاستمرار بعد الأخطاء |
| TC-07/08 | Report → Repair → Undo عبر Structures |
| TC-09 | Synchronized deletion |
| TC-10 | Menu يستدعي Sort ويحافظ على Full records |
| TC-11/12 | Full-capacity checks قبل العمليات المدمرة |
| Demo | النهاية List/BST/Queue/Stack=`3/3/1/0` وExit آمن |

تم Compile بـC++11 وتحققت الحالات الرسمية **13/13 PASS**.

## ملف التسليم الفردي

[CS212_StreetlightRepair_200083256.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200083256.txt)

يرفع Hamza ملفه الشخصي TXT على eLearning؛ رفع قائد الفريق لا يغني عن ملفات باقي الأعضاء.
