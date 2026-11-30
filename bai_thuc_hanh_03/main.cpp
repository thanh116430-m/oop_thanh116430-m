
#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// ===================== BANG LOAI XE =====================
// Muon them loai xe hoac doi gia thi chi sua tai day.
const int SO_LOAI = 3;
const string TEN_LOAI[SO_LOAI] = {"Car", "Motorcycle", "Bicycle"};
const double GIA_LOAI[SO_LOAI] = {6.0, 4.0, 2.0};

// Tra ve vi tri cua loai xe trong bang, -1 neu khong hop le
int chi_so_loai(const string& loai) {
    for (int i = 0; i < SO_LOAI; i++)
        if (TEN_LOAI[i] == loai) return i;
    return -1;
}

// ===================== LOP PHUONG TIEN =====================
class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi_do;

public:
    phuong_tien(int ma, const string& loai, int gio, int tg);

    int lay_ma_xe() const { return ma_xe; }
    const string& lay_loai_xe() const { return loai_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }
    double lay_phi() const { return phi_do; }

    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_loai_xe(const string& loai) { loai_xe = loai; tinh_phi(); }
    void dat_gio_vao(int gio) { gio_vao = gio; tinh_phi(); }
    void dat_tg_do(int tg) { tg_do = tg; tinh_phi(); }

    void tinh_phi();
    void hien_thi() const;
};

phuong_tien::phuong_tien(int ma, const string& loai, int gio, int tg)
    : ma_xe(ma), loai_xe(loai), gio_vao(gio), tg_do(tg), phi_do(0) {
    tinh_phi();
}
void phuong_tien::tinh_phi() {
    int i = chi_so_loai(loai_xe);
    double gia = (i >= 0) ? GIA_LOAI[i] : 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double he_so_dau = cao_diem ? 1.30 : 0.95;
    phi_do = gia * (min(tg_do, 2) * he_so_dau + max(tg_do - 2, 0) * 0.90);
}

void phuong_tien::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << loai_xe
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << phi_do << "\n";
}

// ===================== LOP BAI XE =====================
class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    int so_xe;
    phuong_tien** ds_xe;    // mang dong chua con tro toi tung xe

    void giai_phong();
    void hoan_doi(bai_xe& khac);
    int tim_xe(int ma_xe) const;

public:
    bai_xe(int ma, char kt);
    ~bai_xe();                                  // Rule of Three
    bai_xe(const bai_xe& khac);
    bai_xe& operator=(const bai_xe& khac);

    void resize(int suc_chua_moi);
    bool them(const phuong_tien& v);
    bool xoa(int ma_xe);

    int lay_ma() const { return ma_bai; }
    int lay_suc_chua() const { return suc_chua; }
    bool chua(int ma_xe) const { return tim_xe(ma_xe) != -1; }

    void hien_thi() const;
    int hien_thi_theo_loai(const string& loai) const;
    void thong_ke(int dem[], double tong[]) const;
};

bai_xe::bai_xe(int ma, char kt)
    : ma_bai(ma), kich_thuoc(kt),
      suc_chua(kt == 'S' ? 1 : kt == 'M' ? 2 : 3),
      so_xe(0), ds_xe(nullptr) {
    ds_xe = new phuong_tien*[suc_chua]();       // () : moi o = nullptr
}

void bai_xe::giai_phong() {
    for (int i = 0; i < so_xe; i++) {
        delete ds_xe[i];
        ds_xe[i] = nullptr;
    }
    delete[] ds_xe;
    ds_xe = nullptr;
    so_xe = 0;
    suc_chua = 0;
}

bai_xe::~bai_xe() { giai_phong(); }
bai_xe::bai_xe(const bai_xe& khac)
    : ma_bai(khac.ma_bai), kich_thuoc(khac.kich_thuoc),
      suc_chua(khac.suc_chua), so_xe(0), ds_xe(nullptr) {
    ds_xe = new phuong_tien*[suc_chua]();
    try {
        for (; so_xe < khac.so_xe; so_xe++)
            ds_xe[so_xe] = new phuong_tien(*khac.ds_xe[so_xe]);
    } catch (...) {
        giai_phong();       // constructor loi thi destructor khong duoc goi
        throw;
    }
}

void bai_xe::hoan_doi(bai_xe& khac) {
    swap(ma_bai, khac.ma_bai);
    swap(kich_thuoc, khac.kich_thuoc);
    swap(suc_chua, khac.suc_chua);
    swap(so_xe, khac.so_xe);
    swap(ds_xe, khac.ds_xe);
}

// Tao ban sao truoc, trao du lieu sau; ban_sao tu huy du lieu cu
bai_xe& bai_xe::operator=(const bai_xe& khac) {
    if (this != &khac) {
        bai_xe ban_sao(khac);
        hoan_doi(ban_sao);
    }
    return *this;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (int i = 0; i < so_xe; i++)
        if (ds_xe[i]->lay_ma_xe() == ma_xe) return i;
    return -1;
}

void bai_xe::resize(int suc_chua_moi) {
    if (suc_chua_moi <= 0 || suc_chua_moi < so_xe) return;
    phuong_tien** moi = new phuong_tien*[suc_chua_moi]();
    copy(ds_xe, ds_xe + so_xe, moi);    // chi chep con tro
    delete[] ds_xe;                     // khong delete tung xe
    ds_xe = moi;
    suc_chua = suc_chua_moi;
}

bool bai_xe::them(const phuong_tien& v) {
    if (chua(v.lay_ma_xe())) return false;
    if (so_xe == suc_chua) resize(suc_chua * 2);
    ds_xe[so_xe] = new phuong_tien(v);
    so_xe++;
    return true;
}

bool bai_xe::xoa(int ma_xe) {
    int vt = tim_xe(ma_xe);
    if (vt == -1) return false;
    delete ds_xe[vt];
    for (int i = vt; i < so_xe - 1; i++)
        ds_xe[i] = ds_xe[i + 1];
    ds_xe[so_xe - 1] = nullptr;
    so_xe--;
    return true;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe << "/" << suc_chua << " xe\n";
    for (int i = 0; i < so_xe; i++)
        ds_xe[i]->hien_thi();
}

// Chi in cac xe dung loai, tra ve so xe tim thay
int bai_xe::hien_thi_theo_loai(const string& loai) const {
    int dem = 0;
    for (int i = 0; i < so_xe; i++) {
        if (ds_xe[i]->lay_loai_xe() != loai) continue;
        if (dem == 0) cout << "Bai " << ma_bai << ":\n";
        ds_xe[i]->hien_thi();
        dem++;
    }
    return dem;
}

void bai_xe::thong_ke(int dem[], double tong[]) const {
    for (int i = 0; i < so_xe; i++) {
        int l = chi_so_loai(ds_xe[i]->lay_loai_xe());
        if (l >= 0) {
            dem[l]++;
            tong[l] += ds_xe[i]->lay_phi();
        }
    }
}

struct het_du_lieu {};    
string nhap_chuoi(const string& loi_nhac) {
    string dong;
    cout << loi_nhac;
    if (!getline(cin, dong)) throw het_du_lieu();
    istringstream in(dong);
    string tu, du;
    in >> tu;
    if (in >> du) tu.clear();   // nhap thua tu -> coi nhu khong hop le
    return tu;
}
int nhap_so(const string& loi_nhac, int nho_nhat = 1, int lon_nhat = INT_MAX) {
    while (true) {
        istringstream in(nhap_chuoi(loi_nhac));
        int x;
        char du;
        if (in >> x && !(in >> du) && x >= nho_nhat && x <= lon_nhat) return x;
        cout << "Vui long nhap so nguyen tu " << nho_nhat;
        if (lon_nhat != INT_MAX) cout << " den " << lon_nhat;
        cout << "!\n";
    }
}
char nhap_kich_thuoc() {
    while (true) {
        string s = nhap_chuoi("Kich thuoc (S/M/L): ");
        if (s == "S" || s == "M" || s == "L") return s[0];
        cout << "Kich thuoc khong hop le!\n";
    }
}

string nhap_loai() {
    while (true) {
        string loai = nhap_chuoi("Loai (Car/Motorcycle/Bicycle): ");
        if (chi_so_loai(loai) != -1) return loai;
        cout << "Loai xe khong hop le!\n";
    }
}
// ===================== LOP HE THONG =====================
class SystemInterface {
private:
    int suc_chua;
    int so_bai;
    bai_xe** ds_bai;    
    void giai_phong();
    void hoan_doi(SystemInterface& khac);
    int tim_bai(int ma) const;
    bool trung_ma_xe(int ma) const;
    bool chua_co_bai() const;
    int chon_bai() const;
    void tao_bai();
    void them_xe();
    void xoa_bai();
    void lay_xe_ra();
    void hien_thi_tat_ca() const;
    void hien_thi_mot_bai() const;
    void liet_ke_theo_loai() const;
    void bao_cao_phi() const;

public:
    SystemInterface();
    ~SystemInterface();                                
    SystemInterface(const SystemInterface& khac);
    SystemInterface& operator=(const SystemInterface& khac);

    void resizeSystem(int suc_chua_moi);
    void runMenu();
};
SystemInterface::SystemInterface() : suc_chua(5), so_bai(0), ds_bai(nullptr) {
    ds_bai = new bai_xe*[suc_chua]();
}
void SystemInterface::giai_phong() {
    for (int i = 0; i < so_bai; i++) {
        delete ds_bai[i];       // destructor cua bai_xe se xoa cac xe
        ds_bai[i] = nullptr;
    }
    delete[] ds_bai;
    ds_bai = nullptr;
    so_bai = 0;
    suc_chua = 0;
}

SystemInterface::~SystemInterface() { giai_phong(); }

SystemInterface::SystemInterface(const SystemInterface& khac)
    : suc_chua(khac.suc_chua), so_bai(0), ds_bai(nullptr) {
    ds_bai = new bai_xe*[suc_chua]();
    try {
        for (; so_bai < khac.so_bai; so_bai++)
            ds_bai[so_bai] = new bai_xe(*khac.ds_bai[so_bai]);
    } catch (...) {
        giai_phong();
        throw;
    }
}

void SystemInterface::hoan_doi(SystemInterface& khac) {
    swap(suc_chua, khac.suc_chua);
    swap(so_bai, khac.so_bai);
    swap(ds_bai, khac.ds_bai);
}

SystemInterface& SystemInterface::operator=(const SystemInterface& khac) {
    if (this != &khac) {
        SystemInterface ban_sao(khac);
        hoan_doi(ban_sao);
    }
    return *this;
}

void SystemInterface::resizeSystem(int suc_chua_moi) {
    if (suc_chua_moi <= 0 || suc_chua_moi < so_bai) return;
    bai_xe** moi = new bai_xe*[suc_chua_moi]();
    copy(ds_bai, ds_bai + so_bai, moi);
    delete[] ds_bai;
    ds_bai = moi;
    suc_chua = suc_chua_moi;
}

int SystemInterface::tim_bai(int ma) const {
    for (int i = 0; i < so_bai; i++)
        if (ds_bai[i]->lay_ma() == ma) return i;
    return -1;
}

bool SystemInterface::trung_ma_xe(int ma) const {
    for (int i = 0; i < so_bai; i++)
        if (ds_bai[i]->chua(ma)) return true;
    return false;
}

bool SystemInterface::chua_co_bai() const {
    if (so_bai == 0) cout << "Chua co bai do!\n";
    return so_bai == 0;
}

// Hoi ma bai, tra ve vi tri trong mang hoac -1
int SystemInterface::chon_bai() const {
    if (chua_co_bai()) return -1;
    int vt = tim_bai(nhap_so("Ma bai: "));
    if (vt == -1) cout << "Khong tim thay bai do!\n";
    return vt;
}

void SystemInterface::tao_bai() {
    int ma = nhap_so("Ma bai: ");
    if (tim_bai(ma) != -1) {
        cout << "Ma bai da ton tai!\n";
        return;
    }
    char kt = nhap_kich_thuoc();
    if (so_bai == suc_chua) resizeSystem(suc_chua * 2);
    ds_bai[so_bai] = new bai_xe(ma, kt);
    so_bai++;
    cout << "Da tao bai " << ma << "\n";
}

void SystemInterface::them_xe() {
    int vt = chon_bai();
    if (vt == -1) return;

    int ma = nhap_so("Ma xe: ");
    if (trung_ma_xe(ma)) {
        cout << "Ma xe da ton tai!\n";
        return;
    }
    string loai = nhap_loai();
    int gio = nhap_so("Gio vao (0-23): ", 0, 23);
    int tg = nhap_so("Thoi luong (1-23): ", 1, 23);

    phuong_tien v(ma, loai, gio, tg);
    int cu = ds_bai[vt]->lay_suc_chua();
    ds_bai[vt]->them(v);
    if (ds_bai[vt]->lay_suc_chua() > cu)
        cout << "Bai day, mo rong suc chua: " << cu << " -> "
             << ds_bai[vt]->lay_suc_chua() << "\n";
    cout << "Da them xe " << ma << " | Phi: $"
         << fixed << setprecision(2) << v.lay_phi() << "\n";
}

void SystemInterface::xoa_bai() {
    int vt = chon_bai();
    if (vt == -1) return;
    delete ds_bai[vt];
    for (int i = vt; i < so_bai - 1; i++)
        ds_bai[i] = ds_bai[i + 1];
    ds_bai[so_bai - 1] = nullptr;
    so_bai--;
    cout << "Da xoa bai do!\n";
}

void SystemInterface::lay_xe_ra() {
    int vt = chon_bai();
    if (vt == -1) return;
    if (ds_bai[vt]->xoa(nhap_so("Ma xe can lay ra: ")))
        cout << "Da lay xe ra!\n";
    else
        cout << "Khong tim thay xe!\n";
}

void SystemInterface::hien_thi_tat_ca() const {
    if (chua_co_bai()) return;
    for (int i = 0; i < suc_chua; i++)
        if (ds_bai[i] != nullptr) ds_bai[i]->hien_thi();
}

void SystemInterface::hien_thi_mot_bai() const {
    int vt = chon_bai();
    if (vt != -1) ds_bai[vt]->hien_thi();
}

void SystemInterface::liet_ke_theo_loai() const {
    string loai = nhap_loai();
    int dem = 0;
    for (int i = 0; i < so_bai; i++)
        dem += ds_bai[i]->hien_thi_theo_loai(loai);
    if (dem == 0) cout << "Khong co xe thuoc loai nay!\n";
    else cout << "Tong: " << dem << " xe\n";
}

void SystemInterface::bao_cao_phi() const {
    int dem[SO_LOAI] = {0};
    double tong[SO_LOAI] = {0};
    for (int i = 0; i < so_bai; i++)
        ds_bai[i]->thong_ke(dem, tong);     // chi duyet moi xe 1 lan

    for (int l = 0; l < SO_LOAI; l++) {
        cout << TEN_LOAI[l] << ": ";
        if (dem[l] == 0)
            cout << "khong co xe\n";
        else
            cout << dem[l] << " xe | TB: $"
                 << fixed << setprecision(2) << tong[l] / dem[l] << "\n";
    }
}

void SystemInterface::runMenu() {
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n"
                "1. Tao bai do\n"
                "2. Them xe\n"
                "3. Xoa bai do\n"
                "4. Lay xe ra\n"
                "5. Hien thi tat ca bai do\n"
                "6. Hien thi xe theo bai\n"
                "7. Liet ke xe theo loai\n"
                "8. Bao cao phi trung binh\n"
                "9. Thoat\n";
        switch (nhap_so("Chon: ", 1, 9)) {
            case 1: tao_bai(); break;
            case 2: them_xe(); break;
            case 3: xoa_bai(); break;
            case 4: lay_xe_ra(); break;
            case 5: hien_thi_tat_ca(); break;
            case 6: hien_thi_mot_bai(); break;
            case 7: liet_ke_theo_loai(); break;
            case 8: bao_cao_phi(); break;
            case 9:
                cout << "Ket thuc chuong trinh!\n";
                return;
        }
    }
}

int main() {
    try {
        SystemInterface sys;
        sys.runMenu();
    } catch (const het_du_lieu&) {
        cout << "\nKet thuc nhap lieu.\n";    // sys da duoc huy
    }
    return 0;
}
