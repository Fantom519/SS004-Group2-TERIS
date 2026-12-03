# 🎮 F5 - Tetris Game Project (C++ Console)

![University](https://img.shields.io/badge/UIT-VNUHCM-00558d?style=for-the-badge)
![Course](https://img.shields.io/badge/Class-SS004.R11-2ea44f?style=for-the-badge)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen?style=for-the-badge)

Dự án xây dựng tựa game xếp gạch kinh điển **Tetris** chạy trên **Windows Console** bằng ngôn ngữ **C++** theo kiến trúc **Lập trình hướng đối tượng (OOP)**, thuộc đồ án môn học lớp **SS004.R11** (Trường Đại học Công nghệ Thông tin – ĐHQG TP.HCM), thực hiện bởi **Nhóm F5**.

---

## 🛠️ Công cụ & Quy trình làm việc (Tools & Workflow)

Dự án áp dụng quy trình phát triển phân nhánh (Git Feature Branch Workflow) kết hợp quản lý tiến độ theo mô hình Kanban:

### Môi trường lập trình & Quản lý mã nguồn
![VS Code](https://img.shields.io/badge/VS%20Code-007ACC?style=for-the-badge&logo=visual-studio-code&logoColor=white)
![C++](https://img.shields.io/badge/g%2B%2B%20(MinGW)-00599C?style=for-the-badge&logo=gnu&logoColor=white)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white)
![GitHub](https://img.shields.io/badge/GitHub-181717?style=for-the-badge&logo=github&logoColor=white)

### Quản lý tiến độ, Giao tiếp & Báo cáo
![Trello](https://img.shields.io/badge/Trello-0052CC?style=for-the-badge&logo=trello&logoColor=white)
![Slack](https://img.shields.io/badge/Slack-4A154B?style=for-the-badge&logo=slack&logoColor=white)
![Overleaf](https://img.shields.io/badge/Overleaf-47A141?style=for-the-badge&logo=overleaf&logoColor=white)

- **Trao đổi công việc (Slack):** Kênh [`group_2`](https://ss004r11.slack.com/archives/C0CGK4JU4JY) *(Cam kết phản hồi trong vòng 24 giờ)*.
- **Quản lý công việc (Trello):** [Bảng Kanban Game Tetris](https://trello.com/b/aHT5GWbw)
- **Báo cáo & Slide (Overleaf):** [Dự án LaTeX Nhóm F5](https://www.overleaf.com/project/6af40df962b6f6bd36046333/share#28b933768b96cc5bfd9d1662786a051894f7fb4cb3767e5f)

---

## 📌 Tính năng đã hoàn thiện (Features)

- [x] **Kiến trúc hướng đối tượng (OOP):** Thiết kế lớp cơ sở trừu tượng `Blocks` cùng 7 lớp con kế thừa (`BlockI`, `BlockO`, `BlockT`, `BlockS`, `BlockZ`, `BlockJ`, `BlockL`), áp dụng tính đa hình qua phương thức thuần ảo `rotate()`.
- [x] **Hệ thống 7 khối gạch chuẩn (Tetromino):** Sinh ngẫu nhiên 7 loại khối với tỉ lệ ô vuông cân đối (`██`) và mã màu ANSI riêng biệt.
- [x] **Điều khiển & Đẩy tường (Wall Kick):** Hỗ trợ di chuyển trái/phải (`←`/`→`), tăng tốc rơi (`↓` - Soft Drop), thả rơi tức thì (`Space` - Hard Drop, cộng 2 điểm/ô) và xoay $90^\circ$ (`↑`) tự động dịch ngang khi sát biên.
- [x] **Xóa hàng, tính điểm combo & tăng tốc:** Tự động quét và xóa hàng đầy từ dưới lên, tính điểm thưởng theo số hàng ăn cùng lúc (`100 / 300 / 500 / 800` điểm) và giảm thời gian trễ rơi (`speed *= 0.8`) để tăng độ khó.
- [x] **Giao diện UTF-8 chống nhấp nháy:** Sử dụng khung viền hộp UTF-8 và chuỗi thoát ANSI `\033[H` ghi đè khung hình trực tiếp, tích hợp bảng hiển thị điểm, hướng dẫn phím và khung xem trước khối tiếp theo (`NEXT BLOCK`).
- [x] **Quản lý ván chơi & Lưu kỷ lục:** Hỗ trợ màn hình Menu chính, tạm dừng/tiếp tục (`P`), chơi lại ngay (`R`), quay về Menu (`M`), thoát (`Q`) và tự động lưu điểm cao nhất vào tệp `highscore.txt`.

---

## 🎮 Hướng dẫn điều khiển (Controls)

| Phím | Chức năng |
| :---: | :--- |
| `←` / `→` | Di chuyển khối gạch sang trái / phải |
| `↑` | Xoay khối gạch $90^\circ$ theo chiều kim đồng hồ |
| `↓` | Tăng tốc độ rơi từng ô (*Soft Drop*) |
| `Space` | Thả khối rơi thẳng xuống đáy ngay lập tức (*Hard Drop*) |
| `P` | Tạm dừng hoặc tiếp tục ván chơi |
| `R` | Chơi lại ván mới ngay khi *Game Over* |
| `M` | Quay về màn hình Menu chính khi *Game Over* |
| `Q` | Lưu điểm và thoát ván chơi hiện tại |

---

## 🏗️ Cấu trúc dự án (Project Structure)

Toàn bộ mã nguồn được tổ chức tập trung và phân chia thành 3 phần rõ ràng trong tệp `sourceTetris.cpp` để thuận tiện biên dịch trên mọi môi trường Windows:

```text
SS004-Group2-TERIS/
├── sourceTetris.cpp    # Mã nguồn chính (Phần 1: Hằng số & OOP Blocks; Phần 2: UI & Luật chơi; Phần 3: Luồng game)
├── highscore.txt       # Tệp lưu trữ điểm kỷ lục cao nhất (tự động tạo/cập nhật khi chơi)
├── .gitignore          # Loại trừ các tệp thực thi biên dịch (.exe) và cấu hình cá nhân
└── README.md           # Tài liệu giới thiệu và hướng dẫn sử dụng dự án
