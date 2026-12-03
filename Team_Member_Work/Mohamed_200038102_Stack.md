# Mohamed Ahmed Abdelkhalek Gohary — 200038102

## الدور المطلوب منه بالظبط

مسؤول عن تنفيذ **RepairStack** داخل `Stack.h` لاستخدامه كتاريخ إصلاحات يعمل بنظام **LIFO — Last In, First Out**.

المطلوب منه:

- تخزين Pole ID وTechnician لآخر 100 Repairs كحد أقصى.
- `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`.
- `remove(id)` لحذف Repair الخاص بعمود عند حذف العمود من النظام.
- `display()` لعرض الأحدث أولًا.
- منع الكتابة عند Full والقراءة/الحذف غير الآمن عند Empty.

هو مسؤول عن Structure نفسها. ربطها بالـMenu داخل `main.cpp` وعملية Undo الكاملة جزء من تكامل Hamza.

## مكان الشغل الرسمي

- **الملف التنفيذي:** [Source_Code/Stack.h](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/Stack.h)
- **الدليل داخل التقرير:** Section 6 في Implementation Explanation، وSection 9 في Team Contributions.
- **الاختبارات المرتبطة:** [Tests/test_cases.md](../CS212_Project_77_Streetlight_Repair_Desk/Tests/test_cases.md)

المسار الكامل داخل الـrepository:

```text
CS212_Project_77_Streetlight_Repair_Desk/Source_Code/Stack.h
```

## كيف تم تنفيذ العمل

### 1. تحديد البيانات

تم استخدام:

```text
poleIDs[100]
techNames[100]
topIndex = -1
```

القيمة `-1` تعني Empty، والقيمة `99` تعني أن الـStack يحتوي 100 عناصر.

### 2. العمليات الأساسية

- `isEmpty()` يفحص `topIndex == -1`.
- `isFull()` يفحص `topIndex == 99`.
- `size()` يرجع `topIndex + 1`.
- `push(id, tech)` يفحص Full أولًا، ثم يزيد `topIndex` ويخزن ID وTechnician في الموقع الجديد.
- `peek()` يرجع ID الموجود في الأعلى دون تغيير `topIndex`.
- `pop()` يحتفظ بـID العلوي ثم ينقص `topIndex`، وبذلك يخرج الأحدث أولًا.

لم يتم استخدام `std::stack`؛ التنفيذ Manual بالـArrays.

### 3. الحذف عند Delete Pole

`remove(id)` يمر على العناصر من الأسفل إلى الأعلى، وينسخ فقط العناصر التي لا تطابق ID إلى مواقع متتالية. بعدها يعدّل `topIndex`. بهذه الطريقة تختفي Repair history الخاصة بالعمود المحذوف مع بقاء ترتيب الآخرين.

### 4. الاستخدام داخل المشروع

- عند Repair ناجح، `main.cpp` يستدعي `stack.push(id, tech)`.
- عند Undo، يستخدم `stack.peek()` لفحص أحدث Repair، ثم `pop()` فقط عندما يمكن إعادته إلى Queue.
- عند Delete Pole، يستدعي `stack.remove(id)` حتى لا يبقى ID قديم.

## الاختبارات التي تثبت الشغل

| Test | ما يثبته |
|---|---|
| TC-04 | Empty Undo لا يسبب Crash |
| TC-07 | Repair يضيف Pole 101 وTechnician إلى Stack |
| TC-08 | Undo يتعامل مع أحدث Repair بنظام LIFO |
| TC-09 | حذف Pole يحذف تاريخه من Stack |
| TC-11 | عند 100 Repairs يظهر Full ولا يتم فقدان Report المنتظر |

التكلفة: `push/pop/peek/size/isEmpty/isFull` هي **O(1)**، و`remove/display` هما **O(s)** حيث `s` عدد الـRepairs.

## ملف التسليم الفردي

يرفع Mohamed على eLearning ملفه فقط:

[CS212_StreetlightRepair_200038102.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200038102.txt)

هذا الملف التعليمي و`Stack.h` لا يرفعان كملفات فردية إضافية؛ الكود موجود داخل رابط الفريق المكتوب في الـTXT.
