# Isi_ve_Malzeme_Laboratuvari_Proje_Odevi

## Proje Hakkında

Bu projede, bir malzeme mühendisinin laboratuvar ortamında 8 farklı malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) üzerinde 9 farklı ısıl deneyi yapmasını simüle eden konsol tabanlı bir C programı geliştirilmiştir. Tüm hesaplamalar SI birimleriyle yapılmakta ve her deneyin sonunda "Deney Tutanağı" formatında çıktı üretilmektedir.

## Kullanılan Yöntemler ve Kurallar

Ödev yönergesinde belirtilen kurallara uygun olarak programda şu yapılar kullanılmıştır:

Paralel Diziler: struct kullanılmadan malzeme adları için const char *malzemeler[8], fiziksel özellikler için 4 ayrı double dizisi tanımlanmıştır. Suyun özgül ısısı (c_su = 4186.0) #define ile sabitlenmiştir.
Pointer Aritmetiği: Dizi elemanlarına köşeli parantez ([i]) yerine yalnızca *(dizi + i) şeklinde pointer aritmetiği ile erişilmiştir.
Dinamik Bellek: Her deney fonksiyonunda 8 elemanlı sonuç dizisi malloc ile ayrılmış, NULL kontrolü yapılmış ve yazdırma bitiminde tutanakSonlandir fonksiyonu içinde free ile serbest bırakılmıştır.
Girdi Doğrulama: Negatif olamayan değerler (kütle, uzunluk, alan, hacim, kalınlık, güç) pozitifDeger fonksiyonu içinde ?: (ternary) operatörü ile mutlak değere çevrilmiş; sıfıra bölme hataları do-while döngüleriyle engellenmiştir.
Ortak Fonksiyonlar: En yüksek ve en düşük sonucu veren malzemeyi bulmak için enBuyukEnKucuk, tutanak çıktısını düzenlemek için tutanakYaz ve tutanakSonlandir fonksiyonları yazılmıştır.

## Programdaki Deneyler
1-Isı Miktarı Deneyi                                                                      
2-Sıcaklık Değişimi Deneyi                                                        
3-Kütle Ölçüm Deneyi                                                
4-Isı Sığası Deneyi                                                
5-Boyca Uzama Deneyi                                                
6-Hacimce Genleşme Deneyi                                          
7-Isı İletimi Deneyi                                      
8-Isıtıcı Süresi Deneyi                                              
9-Isıl Denge (Kalorimetre) Deneyi                                    

## Nasıl Çalıştırılır?
Depodaki main.c dosyasını bilgisayarınıza indirin.
Code::Blocks (veya herhangi bir C IDE'si) üzerinden main.c dosyasını açın.
Build and Run (F9) tuşuna basarak programı derleyip konsol ekranında çalıştırın.
Açılışta mühendis adı ve sicil numarasını girdikten sonra menüden 1–9 arası bir deney seçerek hesaplamaları yapabilirsiniz.


## Hazırlayan
Ad Soyad: Alper Karaatlı                                          
Öğrenci No: 26360859077                                          
Üniversite: Bursa Teknik Üniversitesi                                          
Bölüm: Bilgisayar Mühendisliği (Algoritma ve Programlama)                                        
