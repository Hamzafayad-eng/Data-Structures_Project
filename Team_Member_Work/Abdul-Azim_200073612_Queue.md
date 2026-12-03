# Abdul-Azim Ibrahim Abdul-Azim Ibrahim Jabr — 200073612

## الدور المطلوب منه بالظبط

مسؤول عن تنفيذ **RepairQueue** داخل `Queue.h` لإدارة Broken Light Reports بنظام **FIFO — First In, First Out**.

المطلوب منه:

- تخزين Pole ID وFault Issue لحد أقصى 100 Reports.
- `enqueue`, `dequeue`, `front`, `getRear`.
- `isEmpty`, `isFull`, `size`, `contains`.
- `remove(id)` عند حذف Pole له Report منتظر.
- Circular Array لإعادة استخدام الأماكن التي تم تحريرها.
- Display بترتيب الانتظار الصحيح.

ربط Report/Repair/Undo بالـMenu يتم في `main.cpp` ضمن تكامل Hamza.

## مكان الشغل الرسمي

- **الملف التنفيذي:** [Source_Code/Queue.h](../CS212_Project_77_Streetlight_Repair_Desk/Source_Code/Queue.h)
- **Code screenshot:** [code_03_queue_circular.png](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/code_03_queue_circular.png)
- **الاختبارات:** [Tests/test_cases.md](../CS212_Project_77_Streetlight_Repair_Desk/Tests/test_cases.md)

```text
CS212_Project_77_Streetlight_Repair_Desk/Source_Code/Queue.h
```

## كيف تم تنفيذ العمل

### 1. البيانات وحالة Empty

```text
poleIDs[100]
issues[100]
frontIndex = -1
rearIndex = -1
itemCount = 0
```

استخدام `itemCount` يجعل Empty وFull واضحين؛ لا يعتمد الكود فقط على تساوي front وrear.

### 2. Enqueue

- يفحص `itemCount == 100` قبل الكتابة.
- أول عنصر يجعل front/rear يساويان صفرًا.
- بعد ذلك يستخدم:

```cpp
rearIndex = (rearIndex + 1) % 100;
```

- يخزن ID وIssue ويزيد `itemCount`.

### 3. Dequeue وFront

- `front()` يقرأ أقدم ID دون حذف.
- `dequeue()` يفحص Empty، يقرأ من front، ويقلل `itemCount`.
- إذا أصبحت Queue فارغة يعيد المؤشرين إلى `-1`.
- وإلا يحرك front بالمعادلة:

```cpp
frontIndex = (frontIndex + 1) % 100;
```

### 4. Contains وRemove

- `contains(id)` يزور `itemCount` عناصر باستخدام `(frontIndex + i) % 100`؛ يستخدمه `main.cpp` لمنع Report مكرر.
- `remove(id)` يدير العدد الحالي من العناصر، ويعيد Enqueue لكل عنصر لا يطابق ID. لذلك يحافظ على FIFO ولا يترك Report لعمود محذوف.

## الاختبارات التي تثبت الشغل

| Test | ما يثبته |
|---|---|
| TC-04 | Empty Repair وUndo آمنان |
| TC-06 | `contains` يمنع Report مكرر |
| TC-07 | 101 يخرج قبل 102، أي FIFO |
| TC-08 | Undo يعيد Repair إلى نهاية Queue |
| TC-09 | Delete يزيل Report المنتظر |
| TC-12 | Full Queue تمنع Undo دون فقدان Repair |
| TC-13 | Wrap وRemove وDrain يحافظون على الترتيب `1–49, 51–99, 1000` |

`enqueue/dequeue/front/size/isEmpty/isFull` هي **O(1)**، و`contains/remove/display` هي **O(q)**.

## ملف التسليم الفردي

[CS212_StreetlightRepair_200073612.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200073612.txt)

يرفع Abdul-Azim الـTXT فقط من حسابه على eLearning؛ `Queue.h` يظهر للمقيم من رابط الفريق.
