# 112 Acil Durum ve Ambulans Yönlendirme Planlayıcısı (C)

İstanbul Medeniyet Üniversitesi – Bilgisayar Mühendisliği Bölümü **Veri Yapıları ve Algoritmalar** dersi kapsamında saf C dili kullanılarak geliştirilmiş modüler acil durum ve ambulans sevk simülasyon sistemidir.

---

## Ekip Üyeleri ve İş Bölümü

| Rol | Sorumluluk Alanı | İlgili Modüller |
| :--- | :--- | :--- |
| **Kişi A (Algoritma & Arama Motoru)** | Dengeli arama ağacı, prefix tabanlı otomatik tamamlama, sıralama ve ikili arama kütüphanesi | `avl.h/.c`, `trie.h/.c`, `sort_search.h/.c` |
| **Kişi B (Uygulama Mantığı & I/O)** | Öncelik kuyruğu, FIFO kuyruk, Undo yığını, CSV dosya okuma/yazma ve CLI menü yönetimi | `structures.h/.c`, `main.c`, `data/*.csv` |
| **Kişi C (Graf, Optimizasyon & Test)** | Şehir ulaşım grafı, Min-Heap Dijkstra, BFS, dinamik yol kapatma ve birim test / benchmark altyapısı | `graph.h/.c`, `benchmark.h/.c` |

---

## Kullanılan Veri Yapıları ve Algoritmalar

* **Adjacency List Graf & Min-Heap Dijkstra:** Şehir kavşakları ve yolları komşuluk listesi ile modellenmiştir. Trafik yoğunluk katsayısı ($Süre \times Trafik$) hesaba katılarak olay yerine en yakın müsait ambulans ve en yakın boş yataklı hastane $O((V + E) \log V)$ karmaşıklığında hesaplanır.
* **Breadth-First Search (BFS):** En az kavşak/durak geçişli alternatif rotayı bulmak için kullanılır.
* **AVL Ağacı (Balanced BST):** Hastane kayıtlarını ID sırasına göre dengeli tutar; yatak kapasitesi güncellemeleri ve sorgular $O(\log n)$ sürede gerçekleştirilir.
* **Trie (Prefix Tree):** Operatörün kavşak veya hastane adının ilk harflerini yazarak hızlı otomatik tamamlama (autocomplete) yapmasını sağlar.
* **Min-Heap (Öncelik Kuyruğu):** Gelen 112 acil ihbarlarını aciliyet derecesine göre (1: Kritik, 2: Orta, 3: Hafif) önceliklendirir.
* **FIFO Queue:** Tamamlanan müdahale kayıtlarını kronolojik sırayla raporlama kuyruğuna aktarır.
* **Stack (LIFO - Undo Mekanizması):** Trafiğe kapatılan veya açılan yolların geçmişini tutarak tek tuşla geri alma (Undo) sağlar.
* **QuickSort, MergeSort & Binary Search:** Tamamlanan müdahaleleri süreye (`QuickSort`) veya önceliğe (`MergeSort`) göre sıralar; sıralı kayıtlar üzerinde `Binary Search` ile hızlı süre sorgusu yapar.

---

## Zaman ve Uzay Karmaşıklığı Analizi (Big-O)

| Veri Yapısı / Algoritma | Operasyon | En İyi (Best) | Ortalama (Average) | En Kötü (Worst) | Uzay (Space) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **AVL Ağacı** | Insert / Search / Delete | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(n)$ |
| **Trie (Prefix Tree)** | Insert / Prefix Search ($L$: kelime uzunluğu) | $O(L)$ | $O(L)$ | $O(L)$ | $O(N \cdot L)$ |
| **Min-Heap (Priority Queue)** | Push (Ekleme) / Pop (En Kritik İhbar) | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(n)$ |
| **FIFO Queue & Stack (Undo)** | Enqueue / Dequeue / Push / Pop | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)$ |
| **Graf + Min-Heap Dijkstra** | En Kısa Süreli Rota Bulma | $O(E \log V)$ | $O((V+E)\log V)$ | $O((V+E)\log V)$ | $O(V + E)$ |
| **Graf + BFS** | En Az Kavşaklı Rota Bulma | $O(1)$ | $O(V + E)$ | $O(V + E)$ | $O(V)$ |
| **QuickSort** | Müdahale Süresine Göre Sıralama | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ |
| **MergeSort** | Öncelik Derecesine Göre Sıralama | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ |
| **Binary Search** | Sıralı Kayıtlarda Süre Arama | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ |

---

## Derleme ve Çalıştırma

Proje kök dizininde (`AcilDurumPlanlayici/`) terminali açarak aşağıdaki komutlarla derleyip çalıştırabilirsiniz:

```bash
gcc src/main.c src/graph.c src/avl.c src/trie.c src/structures.c src/sort_search.c src/benchmark.c -Iinclude -o acil_durum.exe
./acil_durum.exe