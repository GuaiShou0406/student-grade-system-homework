# C++ Template 延伸自主練習 — 學生成績管理系統

## 專案說明

本專案為「C++ Template 延伸自主練習作業」的第 2 週整合應用小專題。  
以 C++ STL 容器（`vector`）實作學生成績管理系統，並整合 template function 完成最高分 / 最低分統計。

---

## 功能列表

| 選項 | 功能 |
|------|------|
| 1 | Add student |
| 2 | List all students |
| 3 | Sort by score |
| 4 | Search by ID |
| 5 | Show statistics |
| 0 | Exit |

---

## 編譯與執行

### 環境需求
- g++ 支援 C++17（`g++ -std=c++17`）

### 編譯指令
```bash
g++ -std=c++17 main.cpp -o main
```

### 執行
```bash
./main
```

---

## 檔案結構

```
.
├── main.cpp      # 主程式（含 template function、STL vector 操作）
├── README.md     # 本說明文件
└── report.pdf    # 學習報告
```

---

## 使用的 STL 容器

- `vector<Student>` — 儲存所有學生資料，搭配 `sort()` 進行成績排序

## Template Function

```cpp
template <class T>
T getMax(T a, T b) { return (a > b) ? a : b; }

template <class T>
T getMin(T a, T b) { return (a < b) ? a : b; }
```

於 `showStatistics()` 函式中用於計算最高分與最低分。
