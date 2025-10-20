# Sharpe Oranı Hesaplama Aracı

> C dilinde yazılmış, kullanıcıdan aldığı finansal verilerle Sharpe Oranı'nı hesaplayan, **güvenli**, **hataya dayanıklı** ve **sağlam (robust)** bir komut satırı aracıdır.

Bu proje, bir yatırımın risk-getiri performansını ölçen temel bir finansal metrik olan Sharpe Oranı'nı hesaplar. Programın asıl amacı, bir hesaplama yapmaktan öte, C dilinde kullanıcıdan **hataya dayanıklı ve güvenli bir şekilde sayısal girdi almanın** en iyi yollarını (best practices) didaktik bir şekilde göstermektir.

## Proje Hakkında

Bu araç, kullanıcıdan üç temel veriyi yüzde (%) cinsinden girmesini ister:

1.  **Yatırım Getirisi (%)**: Portföyün veya yatırımın toplam getirisi (negatif olabilir).
2.  **Risksiz Faiz Oranı (%)**: Devlet tahvili gibi risksiz kabul edilen bir yatırımın getirisi (negatif olabilir).
3.  **Standart Sapma (%)**: Yatırımın volatilitesi, yani riski (pozitif bir sayı olmalıdır).

Bu verileri aldıktan sonra, aşağıdaki formülü kullanarak Sharpe Oranı'nı hesaplar:

$$
\text{Sharpe Oranı} = \frac{(\text{Yatırım Getirisi} - \text{Risksiz Faiz Oranı})}{\text{Standart Sapma}}
$$

Program, hesaplanan oranı basit bir ölçeğe göre sınıflandırır ("Kötü", "Zayıf", "İyi", "Çok İyi") ve sonucu kullanıcıya özet bir tablo halinde sunar.

---

## Temel Özellikler ve Teknik Detaylar

Bu kod, basit bir hesap makinesinin ötesinde, sağlam yazılım geliştirme ilkelerini sergiler:

* **Güvenli Girdi Yönetimi**: `scanf` gibi güvensiz ve kullanımı zor fonksiyonlar yerine, bellek taşmasını (buffer overflow) tamamen engelleyen `fgets` fonksiyonu kullanılmıştır. `fgets`, tanımlanan tampon (`buffer[100]`) boyutunu asla aşmaz, bu da programı en yaygın güvenlik açıklarından birine karşı korur.

* **Kapsamlı Girdi Doğrulama**: Kullanıcı girişleri `strtod` ve `endptr` işaretçisi ile atomik düzeyde analiz edilir. Bu sayede:
    * **Tamamen Geçersiz Girişler**: `abc` gibi sayısal olmayan tüm metinler reddedilir. (`endptr == buffer` kontrolü)
    * **Artık Karakter İçeren Girişler**: `12.5 elma` gibi sayıdan sonra alakasız karakterler içeren girişler reddedilir. (`*kontrol != '\n'` kontrolü)
    * **Boş Girişler**: Kullanıcının hiçbir şey yazmadan `Enter` tuşuna basması durumu yakalanır. (`buffer[0] == '\n'` kontrolü)

* **İş Kuralı Zorlaması**: Standart sapmanın `0` veya negatif bir sayı olması engellenir. Bu, hem finansal olarak anlamsız bir girdiyi (negatif risk) hem de programın çökmesine neden olabilecek "sıfıra bölme" (divide-by-zero) çalışma zamanı hatalarını önler.

* **Net Hata Mesajları**: Kullanıcı hatalı bir giriş yaptığında, sorunun ne olduğunu ve ne yapması gerektiğini açıkça belirten geri bildirimler verilir. Program çökmez, kullanıcıyı düzeltmesi için tekrar yönlendirir.

* **Temiz ve Okunabilir Kod**: Değişken isimlendirmeleri, kodun mantıksal bölümlere ayrılması (Değişkenler, Girdi, Hesaplama, Çıktı) ve detaylı yorum satırları ile programın hem kullanımı hem de anlaşılması son derece kolaydır.

---

## Gereksinimler

Programı derlemek için herhangi bir standart C derleyicisi yeterlidir:
* [GCC](https://gcc.gnu.org/) (Linux/macOS üzerinde varsayılan)
* [Clang](https://clang.llvm.org/) (macOS/Linux)
* [MinGW](http://www.mingw.org/) (Windows) veya [WSL (Windows Subsystem for Linux)](https://learn.microsoft.com/tr-tr/windows/wsl/install)

---

## Kurulum ve Derleme

1.  Proje dosyalarını (sadece `sharpe.c` dosyası) bilgisayarınıza indirin.
2.  Bir terminal (Komut İstemi, PowerShell, Bash vb.) açın ve dosyanın bulunduğu dizine gidin.
3.  Aşağıdaki komutu kullanarak programı derleyin:

    ```bash
    gcc -std=c11 -Wall -Wextra -O2 -o sharpe sharpe.c
    ```
    * `-std=c11`: Kodun C11 standardına göre derlenmesini sağlar.
    * `-Wall -Wextra`: Derleyiciyi olası tüm hatalara ve şüpheli kod yapılarına karşı uyarı vermesi için ayarlar. Bu, temiz kod yazmak için çok önemli bir pratiktir.
    * `-O2`: Kodu performans için optimize eder.
    * `-o sharpe`: Oluşturulacak çalıştırılabilir dosyanın adını `sharpe` (veya Windows'ta `sharpe.exe`) olarak belirler.
    * `sharpe.c`: Derlenecek kaynak kod dosyası.

---

## Kullanım

Derleme başarılı olduktan sonra, programı çalıştırmak için terminale şunu yazın:

```bash
./sharpe
```
(Windows kullanıyorsanız `sharpe.exe` veya `.\sharpe.exe` yazmanız gerekebilir.)

Program sizden sırayla üç değeri girmenizi isteyecektir. Değerleri (sadece sayı olarak) girip her birinden sonra `Enter` tuşuna basın.

### Örnek Çalışma

```
./sharpe

==========================================================
               SHARPE ORANI HESAPLAMA ARACI               
==========================================================

Yatirim Getirisi (%): 12.5
Risksiz Faiz Orani (%): 4
Standart Sapma (%): 6.2
```

### Hatalı Giriş Senaryoları

```
Yatirim Getirisi (%): 15 elma
Hata: Gecersiz giris! Lutfen sayi giriniz.
Yatirim Getirisi (%): abc
Hata: Gecersiz giris! Lutfen sayi giriniz.
Yatirim Getirisi (%): 
Hata: Bos giris yapilamaz! Lutfen sayi giriniz.
Yatirim Getirisi (%): 15
Risksiz Faiz Orani (%): 2
Standart Sapma (%): -5
Hata: Standart sapma sifirdan buyuk olmalidir! Lutfen sayi giriniz.
Standart Sapma (%): 8
```

## Örnek Çıktı

Tüm girişler geçerli olduğunda, program aşağıdaki gibi formatlanmış bir sonuç özeti sunar:

```
----------------------------------------------------------
                  SONUC OZETI (% DEGERLER)                
----------------------------------------------------------
  Yatirim Getirisi :    12.5000 %
  Risksiz Faiz     :     4.0000 %
  Standart Sapma   :     6.2000 %
----------------------------------------------------------
  Sharpe Orani     :     1.3710
  Degerlendirme    : Iyi      | Risk basina makul getiri
==========================================================
```

### Negatif Sharpe Oranı Durumu

Getirinin, risksiz faiz oranından düşük olduğu bir senaryo:

```
Yatirim Getirisi (%): 3
Risksiz Faiz Orani (%): 5
Standart Sapma (%): 10

----------------------------------------------------------
                  SONUC OZETI (% DEGERLER)                
----------------------------------------------------------
  Yatirim Getirisi :     3.0000 %
  Risksiz Faiz     :     5.0000 %
  Standart Sapma   :    10.0000 %
----------------------------------------------------------
  Sharpe Orani     :    -0.2000
  Degerlendirme    : Kotu     | Risksiz oranin altinda getiri
  Uyari            : Sharpe orani negatif! Portfoy ek riski karsilayamiyor.
==========================================================
```
