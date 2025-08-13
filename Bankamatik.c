#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define KAYITLI_KISI_SAYISI 10//DEFİNE KULLANMAMIN SEBEİ DAHA SONRA DAHA FAZLA KAYITLI VERİ OLUŞTURMAK İÇİN
#define MAX_UZUNLUK 50

void hesap_bilgilerini_goster(int *hesap_Numaralari, int *telefon_Numaralari, int *sifreler, int *bakiyeler, int *borclar, int *ibanlar, int indeks);
void giris_ekrani();
void Para_Transferi();
void Borc_Odeme();
void Kredi_Cekme();
void Cikis();
int random_kod();

int Yanlis_Giris_Sayaci = 0;
int islem;
int seed;//Benzer yerlerde kullandığım değişkenleri virgül kullanark ayni yerde yazıoyrum ki okunabilirlik artısn satır sayısı artınca kafam karşımasın die
int kod;
int telefon_no, sifre, hesap_no, girilen_kod;
int alici_hesap_no;
int dosya_telefon_no[KAYITLI_KISI_SAYISI], dosya_sifre[KAYITLI_KISI_SAYISI], dosya_hesap_no[KAYITLI_KISI_SAYISI], dosya_kod[KAYITLI_KISI_SAYISI], bakiyeler[KAYITLI_KISI_SAYISI], borclar[KAYITLI_KISI_SAYISI];
int hesap_Numaralari[KAYITLI_KISI_SAYISI], telefon_Numaralari[KAYITLI_KISI_SAYISI], sifreler[KAYITLI_KISI_SAYISI], ibanlar[KAYITLI_KISI_SAYISI], indeks = -1;//indeks  eskiden düzgün çalişiyordu falat nedense sornadan bozldu hep +1 eklio du 1. jesana erişmek isterken 2. hesabaın bilgilerini göstermesine sebeep oluyordu bende inşilyaz değerini -1 yaptım
char isimler[MAX_UZUNLUK][KAYITLI_KISI_SAYISI];

//döngü kur satır okus atırı kontrol et eşleşmesse diğer satıra geç eşleşirse girisyapildi=1 yap hiç eşleşmezse kayıt yok de hesap numarsı eşlmesi yap

void main()
{
    giris_ekrani();

}
int random_kod()
{
    FILE *randosya;
    char dosya_adi[] = "telefona_gelen_kod.txt";
    randosya = fopen(dosya_adi, "w");//dosyayı açıoz

    if (randosya == NULL)
    {
        printf("Dosya acilamadi.\n");
    }

    seed = time(NULL);
    srand(seed);

    kod = 100 + rand() % 900;//100 ile 999 arasında sayilar random gelio (gelmio aslında minggw nin düzeltilmesi lazım)
    girilen_kod = kod;
    fprintf(randosya, "%d\n", kod);// Rasgele üretilen 3 haneli sayı dosyaya yazıoruz
    
    
    fclose(randosya);
    
}
void hesap_bilgilerini_goster(int *hesap_Numaralari, int *telefon_Numaralari, int *sifreler, int *bakiyeler, int *borclar, int *ibanlar, int indeks)//sifreleri neden buraya koydum hatırlamıom ??
{
    FILE *dosya;

    char dosya_adi[] = "hesap.txt";
    dosya = fopen(dosya_adi, "r");

    if (dosya == NULL)
    {
        printf("Dosya acilamadi.\n");
    }

     for (int i = 0; i < KAYITLI_KISI_SAYISI; ++i)
        {
            fscanf(dosya, "%d %d %d %d %d", &hesap_Numaralari[i], &telefon_Numaralari[i], &bakiyeler[i], &borclar[i], &ibanlar[i]);
        }

        printf("\nHesap Bilgileri:\n");
        printf("Hesap No: %d\n", hesap_Numaralari[indeks]);
        printf("Bakiye: %d TL\n", bakiyeler[indeks]);
        printf("Borc: %d TL\n", borclar[indeks]);
        printf("IBAN No: %d\n", ibanlar[indeks]);
        //printf("Ad: %c\n", isimler[i]);
        //ad hiç çalışmıyor bşak bir şekilde basmak gerek ekrana
        //kaldırdım olmadı

        fclose(dosya);
}
void giris_ekrani()
{
    FILE *giris_dosya;
    char dosya_adi[] = "kullanici_bilgileri.txt";
    if(giris_dosya == NULL)
    {
        printf("Dosya acilamadi");
    }
    
    giris_dosya = fopen(dosya_adi, "r");

    for (int i = 0; i < KAYITLI_KISI_SAYISI; ++i)
    {
        //10 tane kişini verisini okyuyp array in içine i ni değerine deki sıragya kaydeicek
        fscanf(giris_dosya, "%d %d %d", &dosya_hesap_no[i], &dosya_telefon_no[i], &dosya_sifre[i]);//10 tane kişini verisini okyuyp array in içine i ni değerine deki sıragya kaydeicek
    }

    printf("Hesap Numarasi: ");
    scanf("%d", &hesap_no);

    printf("Telefon Numarasi: ");
    scanf("%d", &telefon_no);

    printf("Sifre: ");//kaç haneli ise şifre 4 hanelei 
    scanf("%d", &sifre);

    for (int i = 0; i < KAYITLI_KISI_SAYISI; ++i)
    {

        // buraya bir adet şifreyi 3 kere arad arda giriş yapınca hesabı kitlencek
        while(Yanlis_Giris_Sayaci != 3)
        {
            
            if(dosya_sifre[i] == sifre)
            {
                break;//bu break şuraya çıkar
            }
                ++Yanlis_Giris_Sayaci;
                printf("Yanlis girsi tespit edildi.. lutfen tekrar giriniz");
        }
        //şuraya çıktı

/*        if(dosya_sifre[i] != sifre)
        {
            ++Yanlis_Giris_Sayaci;
            if(Yanlis_Giris_Sayaci == 3)
            {
                printf("%d",Yanlis_Giris_Sayaci);
                printf("3 kere yanlis giris yapildi ..");
            }
        }*/
        if (dosya_hesap_no[i] == hesap_no && dosya_telefon_no[i] == telefon_no )
        {
            indeks = i;
            printf("\n\nKod Txt Dosyasina Gonderildi..\n");
            printf("Lutfen telefona_gelen_kod.txt dosyasina gelen kodu giriniz:");
            random_kod();
            scanf("%d", &kod);

            if (girilen_kod == kod)//asıl olay şimdi başılıyor reiiiss
            {
                printf("***********Tugkan Online Bankacilik***********\n");
                hesap_bilgilerini_goster(hesap_Numaralari, telefon_Numaralari, sifreler, bakiyeler, borclar, ibanlar, indeks);

                printf("Lutfen Yapacaginiz islemi tuslayiniz..\n");
                printf("Para Transferi[1]\n");
                printf("Borc Odeme[2]\n");
                printf("Kredi Basvurus[3]\n");
                printf("Cikis Yap[4]\n");

                do// do while kullancam menu işlemlerinde do while kullanılır
                {
                    scanf("%d", &islem);

                    switch (islem)
                    {
                    case 1:Para_Transferi();
                        break;
                    case 2:Borc_Odeme();
                        break;
                    case 3:Kredi_Cekme();
                        break;
                    case 4:Cikis();
                        break;
                    default: printf("Gecersiz islem! Lutfen gecerli bir islem seciniz.\n");
                        break;
                    }
                } while (islem > 4 || islem < 1);
            }
            else
            {
                printf("Girilen kod yanlis, lutfen kontrol ediniz.\n");//girilen kod yanlış ise buray gelcek
            }
        }
    }
    printf("Girilen bilgiler ve ya sifreniz yanlis. Lutfen tekrar giris yapiniz..\n");// abi benim burayı çok acilinden çözmem lazım çözemiom ne yapcam la buraya 
    getch();
    fclose(giris_dosya);
}
void Para_Transferi()
{
    //iki tane değiken var abi biri göndernin biri alananın bizim zaten gönderen için bir değişkenimiz var bu değişkenin adı indeks ne yani indeks hesap_bilgileri_goster de kullandık
    //ne işe yarıo abi o indeks dosyadan okuduğumuz veriyi değikene kaydedioz değişkenler de array oldukları için hnagisi oldukalrını bize belirtiyor
    //if(gonderen_bakiye >=)
    /*
    hesabıma erişirim daha sonra hesap ekranını basarım daha sorna kullanıcadan transfer yapılacak hesabın bilgilerini girmesini isterim
    girdikten sorna transfer yapılacak paranın miktarını girerim
    hesabptaki bakiye ile karşılaştırım eğer falza girerse yetersiz litit se eğer terkar tutar girmesi ve ya iptal etmesi
    çekilen tutar kadar hesap bakiyesinden düşürtülür.
    */
      FILE *dosya;
    char dosya_adi[] = "Para_transferi.txt";

    dosya = fopen(dosya_adi, "a");

    if (dosya == NULL)//dosyayı bulamazssa die 
    {
        printf("Dosya acilamadi: %s\n", dosya_adi);
        return;
    }

    printf("Hesap Bilgileri:\n");
    printf("Gonderen Hesap No: %d\n", hesap_Numaralari[indeks]);
    printf("Mevcut Bakiye: %d TL\n", bakiyeler[indeks]);

    printf("Transfer yapilacak hesap numarasi: ");
    scanf("%d", &alici_hesap_no);

    int transfer_miktari;
    printf("Transfer miktarini giriniz: ");
    scanf("%d", &transfer_miktari);

    // Gönderilecek paran varmı yetio mu die bakıo birde yanlışlıkla 100 yazacakken 1000000 yazdıysan paran da yoksa gödermesin
    if (transfer_miktari <= 0 || transfer_miktari > bakiyeler[indeks])
    {
        printf("Geçersiz transfer miktarı veya yetersiz bakiye. Transfer işlemi iptal edildi.\n");
        fclose(dosya);
    }

    // Gönderidğimiz parayı kendi hesabımızdan eksiltioz
    bakiyeler[indeks] = bakiyeler[indeks] - transfer_miktari;


    fprintf(dosya, "%d %d %d\n", hesap_Numaralari[indeks], alici_hesap_no, transfer_miktari);

    // alıcının hesabına parayı eklioz ama dikkat burda hangisine erişeceksin 
    for (int i = 0; i < KAYITLI_KISI_SAYISI; ++i)
    {
        if (hesap_Numaralari[i] == alici_hesap_no)
        {
            bakiyeler[i] = bakiyeler[i] + transfer_miktari;
        }
    }

    printf("Transfer işlemi başarıyla gerçekleşti..\n");

    // Dosyaya güncellenmiş bakiyeleri yazıoz gardaş
    fclose(dosya);
    dosya = fopen(dosya_adi, "w");
    for (int i = 0; i < KAYITLI_KISI_SAYISI; ++i)
    {
        fprintf(dosya, "%d %d\n", hesap_Numaralari[i], bakiyeler[i]);
    }
    fclose(dosya);
}
void Borc_Odeme()
{
    printf("Su an bu islemi gercekleştiremıyoruz ..");
    getch();
}
void Kredi_Cekme()
{
    printf("kredi cekme ");
    //bankadan para alırsın 
}
void Cikis()
{
    exit(0);
}