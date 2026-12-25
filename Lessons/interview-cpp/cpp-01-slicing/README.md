**מה ידפיס?**

```cpp
struct Animal {
    virtual std::string sound() const { return "..."; }
};

struct Dog : Animal {
    std::string sound() const override { return "Woof"; }
};

void speak(Animal a) { std::cout << a.sound(); }

int main() {
    Dog d;
    speak(d);
}
```

```quiz
מה יודפס?
- `Woof` | לא. `sound` אמנם וירטואלית, אבל `a` הוא עותק מסוג `Animal`, לא `Dog`.
+ `...` | נכון. `speak` מקבלת `Animal` לפי ערך, ולכן נוצר עותק שיש בו רק את החלק של `Animal`. החלק של `Dog` "נחתך", וזה נקרא **object slicing**.
- שגיאת קומפילציה | לא. מותר להעביר `Dog` למקום שמצפה ל-`Animal`, כי `Dog` יורש ממנו.
```

```quiz
ומה יודפס אם החתימה היא `void speak(const Animal& a)`?
+ `Woof` | נכון. reference לא יוצר עותק. `a` הוא ה-`Dog` המקורי, והקריאה הווירטואלית מגיעה ל-`Dog::sound`.
- `...` | לא. כאן אין עותק, ולכן אין slicing.
- שגיאת קומפילציה | לא. reference ל-`Animal` יכול להצביע על `Dog`.
```

**כלל אצבע:** אובייקטים פולימורפיים מעבירים לפי reference או מצביע, לא לפי ערך.
