# Yusuf Ahmed Muhammad Sayed — 200067726

## الدور المطلوب منه بالظبط

يوسف مسؤول عن **Testing فقط**، وليس عن تعديل Structures أو كتابة Feature جديدة.

شغله هو:

- تحويل R8 وR9 ومتطلبات Testing إلى Test Cases واضحة.
- تحديد Exact Input وExpected Result قبل التشغيل.
- تشغيل التطبيق وتسجيل Actual Result وOutcome دون افتراض النتيجة.
- تغطية Normal وInvalid وEmpty وSingle item وBoundary وIntegration وAlgorithm.
- حفظ Demo Input قابل لإعادة التشغيل.
- توفير Execution screenshots وربطها بالاختبارات.
- مراجعة أن Delete/Repair/Undo لا يفسدان تزامن Structures.

## مكان الشغل الرسمي

| الدليل | المكان |
|---|---|
| جدول الاختبارات | [Tests/test_cases.md](../CS212_Project_77_Streetlight_Repair_Desk/Tests/test_cases.md) |
| Demo input | [Tests/test_inputs.txt](../CS212_Project_77_Streetlight_Repair_Desk/Tests/test_inputs.txt) |
| Testing داخل التقرير | `Report/CS212_Project_77_Streetlight_Repair_Desk_Report.docx` — Section 7 |
| دوره ومساهمته | نفس التقرير — Section 9 |
| صور التنفيذ | [Screenshots/](../CS212_Project_77_Streetlight_Repair_Desk/Screenshots/) |

المساران الأساسيان:

```text
CS212_Project_77_Streetlight_Repair_Desk/Tests/test_cases.md
CS212_Project_77_Streetlight_Repair_Desk/Tests/test_inputs.txt
```

## كيف تم تنفيذ عمل الاختبار

### 1. إعداد الحالات

تم تقسيم العمل إلى 13 Test Cases:

- TC-01: Normal display وTraversals وCounts.
- TC-02: Search وUpdate وMissing ID.
- TC-03: Non-numeric وInvalid choice وNonpositive وDuplicate.
- TC-04: Empty structures.
- TC-05: Single item وRoot-only BST.
- TC-06: Duplicate repair report.
- TC-07: FIFO Repair وLIFO history.
- TC-08: Undo وإعادة Report إلى Queue rear.
- TC-09: Synchronized deletion من List/BST/Queue/Stack.
- TC-10: Bubble Sort واتساق الحقول.
- TC-11: Full Stack مع Report منتظر.
- TC-12: Full Queue أثناء Undo.
- TC-13: Circular Queue wrap وremove وdrain.

### 2. التشغيل وتسجيل النتائج

تم Compile للنسخة نفسها الموجودة في `Source_Code/` باستخدام C++11، ثم تشغيل Inputs فعلية. لكل حالة سُجل Expected وActual وPASS/FAIL في الجدول. النتيجة الحالية **13/13 PASS**.

الـDemo الرئيسي يعاد من داخل الفولدر الرسمي:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code/main.cpp -o streetlight_app
./streetlight_app < Tests/test_inputs.txt
```

على Windows:

```bat
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code\main.cpp -o streetlight_app.exe
streetlight_app.exe < Tests\test_inputs.txt
```

الحالة النهائية للـDemo هي List/BST/Queue/Stack=`3/3/1/0`.

### 3. الصور والـBoundaries

- تم التقاط Actual console output للـInventory وTraversals وRepair/Undo وSort/Delete وValidation/Empty وCapacity.
- تكرار الـMenu حُذف من بعض الصور للوضوح مع توضيح ذلك في وصف الصورة؛ النتائج نفسها لم تتغير.
- Full Stack انتهى Queue=`1/100` وStack=`100/100`.
- Full Queue انتهى Queue=`100/100` وStack=`1/100`.
- Circular wrap اختُبر مباشرة على Queue بهارنس مؤقت خارج التسليم، وكانت النتيجة `1–49, 51–99, 1000` ثم أصبحت Queue قابلة لإعادة الاستخدام.

التحقق التعليمي الموسع والـtemporary harnesses ليست ملفات تسليم؛ الدليل الرسمي المختصر هو الجدول والصور والـDemo أعلاه.

## ملف التسليم الفردي

يوسف يرفع على eLearning هذا الملف فقط:

[CS212_StreetlightRepair_200067726.txt](../CS212_Project_77_Streetlight_Repair_Desk/CS212_StreetlightRepair_200067726.txt)

لا يرفع `Tests/` أو التقرير أو هذا الشرح بصورة فردية؛ كلها موجودة في رابط الفريق. وملف `Youssef_Testing_Guide_AR.md` القديم شرح تعليمي إضافي وليس التسليم الرسمي.
