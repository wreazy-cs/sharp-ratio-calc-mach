/* BAŞLIK DOSYALARI (HEADER FILES) */
#include <stdio.h>   // Standart Girdi/Çıktı kütüphanesi. 
                     // printf()  -> Ekrana formatlı yazı yazdırmak için.
                     // fgets()   -> Dosyadan/girdiden güvenli satır okumak için.
                     // stdin     -> Standart Girdi akışını (genellikle klavye) temsil eder.
                     // NULL      -> Bir 'hiçlik' işaretçisini temsil eden özel bir makro.

#include <stdlib.h>  // Standart Kütüphane.
                     // strtod()  -> String (metin) bir ifadeyi double (ondalıklı sayı) tipine çevirmek için.
                     // return 1; -> Programı bir hata koduyla sonlandırmak için kullanılır.

/**
 * main fonksiyonu:
 * C programlarının giriş noktasıdır. Program çalıştığında ilk bu fonksiyon çağrılır.
 * 'int' -> Bu fonksiyonun işletim sistemine bir tamsayı (int) durum kodu döndüreceğini belirtir.
 */
int main() { // Not: 'int main(void)' C standartlarında parametresiz fonksiyon için daha nettir, ancak 'int main()' de yaygındır.

    /* -------------------------------------------------------------------------
     * DEĞİŞKEN TANIMLAMALARI
     * ------------------------------------------------------------------------- */
     
    // 'buffer', kullanıcıdan gelen ham metin girdisini (bir satırı) saklamak için kullanılacak bir karakter dizisidir (array).
    // 100 karakterlik yer ayrılmıştır. Bunun 99'u kullanıcı girdisi, 1'i ise metnin sonunu belirten
    // '\0' (null sonlandırıcı) karakteri içindir. Bu, 'buffer overflow'u engeller.
    char buffer[100];

    // Finansal hesaplamalar için 'double' (çift hassasiyetli kayan noktalı) tip kullanılır.
    double yatirimGetirisi, risksizFaiz, standartSapma, sharpeOrani;

    // 'char *endptr;' -> 'strtod' fonksiyonu için kritik bir İŞARETÇİ (pointer).
    // 'strtod', 'buffer' içindeki metni sayıya çevirirken,
    // sayıya çevirmeyi BIRAKTIĞI YERİN ADRESİNİ bu işaretçiye yazar.
    // Bu sayede "12.5abc" gibi bir girdide, geriye "abc" kaldığını tespit edebiliriz.
    char *endptr;

    // 'gecerli', bir 'bayrak' (flag) değişkenidir.
    // do-while döngülerinde kullanıcının geçerli bir giriş yapıp yapmadığını kontrol etmek için kullanılır.
    // 1 = Geçerli, 0 = Geçersiz.
    int gecerli; 

    /* -------------------------------------------------------------------------
     * BAŞLIK YAZDIRMA
     * ------------------------------------------------------------------------- */
    // Programın ne olduğuna dair estetik bir başlık kısmı.
    printf("\n==========================================================\n");
    printf("               SHARPE ORANI HESAPLAMA ARACI               \n");
    printf("==========================================================\n\n");

    /* =========================================================================
     * 1) YATIRIM GETİRİSİ GİRİŞİ (%)
     * * Bu 'do-while' bloğu, kullanıcı 'gecerli' bir sayı girene kadar tekrar tekrar çalışır.
     * 'gecerli' değişkeni 0 olduğu sürece (!gecerli -> 1 olur, yani 'doğru') döngü devam eder.
     * ========================================================================= */
    do { 
        // Döngünün her yeni denemesinde, girdinin geçerli olduğunu varsayarak başlarız.
        gecerli = 1;

        // Kullanıcıya ne girmesi gerektiğini söylüyoruz.
        // "%%" -> Ekrana tek bir '%' karakteri basmak için kullanılır.
        printf("Yatirim Getirisi (%%): "); // 
        
        // GÜVENLİ OKUMA ADIMI (fgets):
        // 'fgets' 3 parametre alır:
        // 1. buffer: Girdinin kopyalanacağı yer.
        // 2. sizeof(buffer): 'buffer' dizisinin boyutu (100). fgets, bu sınırı ASLA aşmaz.
        // 3. stdin: Verinin 'standart giriş'ten (klavye) okunacağını belirtir.
        //
        // 'fgets' bir hata olursa (örn. giriş akışı kapanırsa) 'NULL' değeri döndürür.
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            // Okuma hatası oldu, programı güvenle sonlandır.
            printf("\nHata: Giris sonlandirildi!\n");
            return 1; // '1' -> Programın bir HATA ile bittiğini işletim sistemine bildirir.
        }

        // BOŞ GİRİŞ KONTROLÜ:
        // Eğer kullanıcı sadece Enter'a basmışsa, 'buffer' dizisinin ilk elemanı '\n' olur.
        if (buffer[0] == '\n') {
            printf("Hata: Bos giris yapilamaz! Lutfen sayi giriniz.\n");
            gecerli = 0;  // Girdiyi geçersiz olarak işaretle.
            continue;     // Bu döngü turunu burada bitir ve döngüye yeniden başla.
        }

        // ÇEVİRME VE DOĞRULAMA ADIMI (strtod):
        // 'strtod' (String to Double) fonksiyonu:
        // 1. buffer: Çevrilecek metni alır.
        // 2. &endptr: 'endptr' işaretçisinin BELLEK ADRESİNİ alır. 'strtod' bu adrese,
        //    sayıyı okumayı bıraktığı yerin adresini yazar.
        yatirimGetirisi = strtod(buffer, &endptr);

        // DOĞRULAMA 1: Hiç sayı okunamadı mı? (örn. "abc")
        // 'endptr' 'buffer'ın başlangıç adresine eşit kalmışsa, hiç çevirme yapılmamıştır.
        if (endptr == buffer) {
            printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
            gecerli = 0; // Geçersiz olarak işaretle.
        
        } else {
            // DOĞRULAMA 2: Sayıdan sonra "artık" karakter var mı? (Örn: "12.5 elma")
            
            // 'kontrol' adında yeni bir işaretçi, 'endptr'in (okumanın durduğu yerin) adresini alır.
            char *kontrol = endptr;

            // 'strtod' durduktan sonra gelen 'boşluk', 'tab' veya 'carriage return'
            // gibi karakterleri atlamak için bir döngü.
            // '*kontrol' -> 'kontrol' işaretçisinin GÖSTERDİĞİ ADRESTİKİ KARAKTERİN DEĞERİ demektir.
            while (*kontrol == '\r' || *kontrol == ' ' || *kontrol == '\t') {
                kontrol++; // İşaretçiyi bellekte bir sonraki karakterin adresine ilerlet.
            }

            // Boşlukları atladıktan sonra, durduğumuz yer ne olmalı?
            // Ya 'fgets'in eklediği '\n' (yeni satır) karakteri olmalı
            // Ya da (çok nadir) giriş tam sınırdaysa '\0' (null sonlandırıcı) olmalı.
            // Eğer bu ikisi dışında bir karakter varsa (örn. "12.5a" girdisindeki 'a'), giriş geçersizdir.
            if (*kontrol != '\n' && *kontrol != '\0') {
                printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
                gecerli = 0; // Geçersiz olarak işaretle.
            }
        }
    } while (!gecerli); // 'gecerli' 0 olduğu sürece (yani !0 -> 1 -> true) döngüye devam et.
    

    /* =========================================================================
     * 2) RİSKSİZ FAİZ ORANI GİRİŞİ (%)
     * * Bu blok, yukarıdaki 'Yatırım Getirisi' bloku ile BİREBİR AYNIDIR.
     * Aynı sağlam doğrulama mantığı 'risksizFaiz' değişkeni için de uygulanır.
     * ========================================================================= */
    do {
        gecerli = 1; // Her denemede 'geçerli' varsay.

        printf("Risksiz Faiz Orani (%%): ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) { // Satırı güvenle oku
            printf("\nHata: Giris sonlandirildi!\n");
            return 1; // Hata durumunda çık
        }

        if (buffer[0] == '\n') { // Boş giriş kontrolü
            printf("Hata: Bos giris yapilamaz! Lutfen sayi giriniz\n");
            gecerli = 0;
            continue; // Döngüye yeniden başla
        }

        risksizFaiz = strtod(buffer, &endptr); // Metni sayıya çevir, 'endptr'i ayarla

        if (endptr == buffer) { // Hiç sayı okunamadıysa ("abc")
            printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
            gecerli = 0;
        
        } else { // Sayı okundu, ama sonrası var mı? ("12.5 elma")
            char *kontrol = endptr; // Artık karakterleri kontrol et
            while (*kontrol == '\r' || *kontrol == ' ' || *kontrol == '\t') { // Boşlukları atla
                kontrol++;
            }
            if (*kontrol != '\n' && *kontrol != '\0') { // '\n' veya '\0' dışında bir şey kaldıysa
                printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
                gecerli = 0; // Geçersiz say
            }
        }
    } while (!gecerli); // Geçerli olana kadar tekrarla
    
    
    /* =========================================================================
     * 3) STANDART SAPMA GİRİŞİ (%)
     * * Bu blok, önceki iki bloka EK OLARAK bir de İŞ KURALI (Business Logic)
     * kontrolü içerir: Standart Sapma > 0 olmalıdır.
     * ========================================================================= */
    do {
        gecerli = 1; // Geçerli varsay

        printf("Standart Sapma (%%): ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) { // Güvenli okuma
            printf("\nHata: Giris sonlandirildi!\n");
            return 1;
        }

        if (buffer[0] == '\n') { // Boş giriş kontrolü
            printf("Hata: Bos giris yapilamaz! Lutfen sayi giriniz.\n");
            gecerli = 0;
            continue; // Döngüye yeniden başla (aşağıdaki kontrolleri atla)
        }

        standartSapma = strtod(buffer, &endptr); // Çevirme

        if (endptr == buffer) { // "abc" kontrolü
            printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
            gecerli = 0;
            continue; // Döngüye yeniden başla (aşağıdaki kontrolleri atla)
        
        } else { // "12.5 elma" kontrolü
            char *kontrol = endptr;
            while (*kontrol == '\r' || *kontrol == ' ' || *kontrol == '\t') { // Boşlukları atla
                kontrol++;
            }
            if (*kontrol != '\n' && *kontrol != '\0') { // Artık karakter kontrolü
                printf("Hata: Gecersiz giris! Lutfen sayi giriniz.\n");
                gecerli = 0;
                continue; // Döngüye yeniden başla (aşağıdaki kontrolleri atla)
            }
        }

        // --- YENİ KONTROL (İŞ KURALI) ---
        // Eğer buraya geldiysek, girişin sayısal olarak geçerli olduğunu biliyoruz.
        // Standart sapma (risk) 0 olamaz (bölme hatası) ve negatif olamaz (anlamsız).
        if (standartSapma <= 0) {
            printf("Hata: Standart sapma sifirdan buyuk olmalidir! Lutfen sayi giriniz.\n");
            gecerli = 0; // Geçersiz olarak işaretle (döngü tekrar edecek)
        }

    } while (!gecerli); // Geçerli olana kadar (hem sayısal hem mantıksal) tekrarla.
    
    
    /* -------------------------------------------------------------------------
     * HESAPLAMA
     * ------------------------------------------------------------------------- */
    // Tüm girdilerimiz artık GÜVENLİ ve GEÇERLİ. Hesaplamayı yapabiliriz.
    // Formül: Sharpe Oranı = (Yatırım Getirisi - Risksiz Faiz Oranı) / Standart Sapma
    sharpeOrani = (yatirimGetirisi - risksizFaiz) / standartSapma;

    // 'const char *' -> 'const' (sabit), bu işaretçilerin gösterdiği METNİN DEĞİŞTİRİLEMEYECEĞİNİ belirtir.
    // '*' (işaretçi), bu değişkenlerin doğrudan metni değil, metnin bellekteki ADRESİNİ tuttuklarını belirtir.
    const char *durumEtiketi;
    const char *durumAciklamasi;


    // 'sharpeOrani < 0' bir mantıksal ifadedir (doğruysa 1, yanlışsa 0).
    // Bu bayrağı 'sharpeNegatif' değişkenine atayarak, sonucu sonda kolayca kontrol edebiliriz.
    int sharpeNegatif = (sharpeOrani < 0);

    // Kademeli bir 'if - else if - else' yapısı kullanarak oranı sınıflandırıyoruz.
    if (sharpeOrani < 0) { // Eşik 1: 0'dan küçük mü?
        durumEtiketi = "Kotu";
        durumAciklamasi = "Risksiz oranin altinda getiri";
    } else 
    if (sharpeOrani < 1) { // Eşik 2: [0, 1) aralığında mı?
        durumEtiketi = "Zayif";
        durumAciklamasi = "Risk icin sinirli fazladan getiri";
    } else
    if (sharpeOrani < 2) { // Eşik 3: [1, 2) aralığında mı?
        durumEtiketi = "Iyi";
        durumAciklamasi = "Risk basina makul getiri";
    } else { // Geriye kalan tek durum: 2'den büyük veya 2'ye eşit.
        durumEtiketi = "Cok Iyi";
        durumAciklamasi = "Risk basina yuksek getiri";
    }

    /* -------------------------------------------------------------------------
     * ÇIKTI (SONUÇLARIN GÖSTERİLMESİ)
     * ------------------------------------------------------------------------- */
    
    // Sonuçları düzgün, hizalı bir tablo gibi göstermek için ayraçlar.
    printf("\n----------------------------------------------------------\n");
    printf("                  SONUC OZETI (%% DEGERLER)                \n");
    printf("----------------------------------------------------------\n");

    // "%10.4f" -> Format belirleyici:
    //   '.4'   : Virgülden sonra 4 ondalık basamak göster.
    //   '10'   : Bu çıktı için TOPLAM 10 karakterlik yer ayır, sağa yasla.
    printf("  Yatirim Getirisi : %10.4f %%\n", yatirimGetirisi);
    printf("  Risksiz Faiz     : %10.4f %%\n", risksizFaiz);
    printf("  Standart Sapma   : %10.4f %%\n", standartSapma);

    printf("----------------------------------------------------------\n"); // Ayraç

    printf("  Sharpe Orani     : %10.4f\n", sharpeOrani); // Oranın kendisi (yüzde değil)

    // "%-8s" -> Format belirleyici:
    //   's'    : 'string' (metin, char*) bas.
    //   '8'    : Toplam 8 karakterlik yer ayır.
    //   '-'    : Metni bu alana SOLA YASLA (left-justified).
    printf("  Degerlendirme    : %-8s | %s\n", durumEtiketi, durumAciklamasi);

    // EK UYARI:
    // Eğer 'sharpeNegatif' bayrağı 1 ise (true) bu uyarıyı bas.
    if (sharpeNegatif) {
        printf("  Uyari            : Sharpe orani negatif! Portfoy ek riski karsilayamiyor.\n");
    }

    printf("==========================================================\n\n"); // Kapanış çerçevesi.
     
    // 'return 0;' -> 'main' fonksiyonu bittiğinde işletim sistemine '0' değeri döndürülür.
    // '0', "program başarıyla, hatasız bir şekilde tamamlandı" anlamına gelen standart koddur.
    return 0;
}