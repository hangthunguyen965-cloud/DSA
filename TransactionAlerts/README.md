# Bài thực hành 6: Phát hiện từ khóa cảnh báo trong nhật ký giao dịch

## 1. Bài toán
Hệ thống thanh toán xuất nhật ký giao dịch hằng ngày. Chương trình lọc các giao dịch có
trạng thái FAILED, tìm mọi lần xuất hiện của các từ khóa lỗi trong thông điệp, rồi xuất
danh sách cảnh báo để đội vận hành ưu tiên xử lý.
Hai thuật toán tìm xâu mẫu được tự cài đặt và đối chiếu với nhau: Brute Force và
Boyer-Moore (Bad Character).

## 2. Dữ liệu
- `data/transactions.txt`: `transaction_id|timestamp|status|message` (16 bản ghi, có
  SUCCESS, PENDING, FAILED).
- `data/keywords.txt`: `keyword|priority` (4 từ khóa: timeout, invalid, duplicate, retry).
- Dòng đầu mỗi file là dòng tiêu đề, chương trình tự bỏ qua.
- Kết quả ghi vào `output/alerts.txt`: `keyword|transaction_id|count|positions_0_based`.

## 3. Cấu trúc thư mục
```
transaction_alerts/
├── TransactionAlerts.cpp
├── readme.md
├── data/
│   ├── transactions.txt
│   └── keywords.txt
└── output/
    └── alerts.txt   (do chương trình tạo ra khi chạy)
```

## 4. Biên dịch và chạy
Mở terminal trong thư mục `TransactionAlerts` (cần có sẵn thư mục `output`):
```
g++ -std=c++17 -Wall TransactionAlerts.cpp -o TransactionAlerts
./TransactionAlerts          (Windows: TransactionAlerts.exe)
```

## 5. Hướng dẫn sử dụng
Chương trình không có menu, chạy một lần là tự động:
1. Đọc hai file dữ liệu trong `data/`.
2. Xử lý các giao dịch FAILED.
3. Ghi `output/alerts.txt` và in tóm tắt ra màn hình (số dòng cảnh báo, kết quả đối chiếu
   hai thuật toán, số phép so sánh ký tự của từng thuật toán).

## 6. Thiết kế
- Struct: `Transaction`, `Keyword`, `AlertRow`.
- Hàm chính: `readTransactions`, `readKeywords`, `bruteForceAll`, `boyerMooreAll`,
  `sortResults`, `writeResults`.
- Chỉ xét status = FAILED; so khớp không phân biệt hoa/thường bằng cách đổi bản sao của
  message và keyword sang chữ thường (dữ liệu ASCII nên vị trí trùng với message gốc).
- Vị trí tính từ 0, tìm mọi lần xuất hiện kể cả chồng lấp.
- Boyer-Moore bản Bad Character: sai tại vị trí j thì dịch max(1, j - last[text[s+j]]);
  khớp đầy đủ thì dịch 1 để giữ mọi vị trí chồng lấp. Đây chưa phải Boyer-Moore đầy đủ
  vì chưa dùng Good Suffix.
- Độ phức tạp trường hợp xấu nhất của cả hai: O(n·m).
- Sắp xếp bằng Insertion Sort: priority tăng dần, sau đó transaction_id tăng dần.

## 7. Xử lý lỗi
- Không mở được file dữ liệu: báo lỗi và dừng chương trình.
- Dòng sai định dạng (thiếu cột, priority không phải số): báo số dòng và bỏ qua.
- Không ghi được `output/alerts.txt` (thiếu thư mục `output`): báo lỗi.
- Hai thuật toán cho kết quả lệch nhau: in cảnh báo kèm mã giao dịch và từ khóa.

## 8. Nhận xét
- Kết quả của Brute Force và Boyer-Moore trùng khớp trên dữ liệu mẫu.
- Số phép so sánh ký tự: Brute Force = [điền số liệu sau khi chạy],
  Boyer-Moore = [điền số liệu sau khi chạy].
- Nhận xét dựa trên số liệu thực tế; không khẳng định Boyer-Moore luôn nhanh hơn vì với
  dữ liệu nhỏ và mẫu ngắn, chênh lệch có thể không đáng kể.