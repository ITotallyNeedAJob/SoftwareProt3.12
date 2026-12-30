#ifndef VMP312_CORE_PIPELINE_HPP
#define VMP312_CORE_PIPELINE_HPP
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
namespace vmp312 {
enum ProjectOption : uint32_t {
    cpDebugMode             = 0x00000002,
    cpCryptValues           = 0x00000008,
    cpIncludeWatermark      = 0x00000020,
    cpRunnerCRC             = 0x00000040,
    cpEncryptRegs           = 0x00000080,
    cpStripFixups           = 0x00008000,
    cpPack                  = 0x00000100,
    cpImportProtection      = 0x00000200,
    cpCheckDebugger         = 0x00000400,
    cpCheckVirtualMachine   = 0x00000800,
    cpMemoryProtection      = 0x00001000,
    cpResourceProtection    = 0x00010000,
    cpCheckKernelDebugger   = 0x00020000,
    cpStripDebugInfo        = 0x00040000,
    cpLoaderCRC             = 0x10000000,
    cpUnregisteredVersion   = 0x40000000,
    cpEncryptBytecode       = 0x80000000,
    cpVirtualFiles          = 0x08000000,
    cpInternalMemoryProtection = 0x04000000,
    cpLoader                = 0x02000000,
    cpMaximumProtection     = cpCryptValues | cpRunnerCRC | cpEncryptRegs |
                              cpPack | cpImportProtection | cpMemoryProtection |
                              cpResourceProtection | cpStripDebugInfo,
    cpUserOptionsMask       = 0x00FFFFFF,
};
enum MessageType { mtInformation, mtWarning, mtError, mtAdded, mtChanged, mtDeleted };
static const size_t MESSAGE_COUNT = 5;
enum CompilationType { ctVirtualization = 0, ctMutation = 1, ctObfuscation = 2 };
enum Algorithm { alNone, alRSA };
enum SerialNumberFlags : uint32_t {
    HAS_USER_NAME     = 0x0001,
    HAS_EMAIL         = 0x0002,
    HAS_EXP_DATE      = 0x0004,
    HAS_MAX_BUILD_DATE= 0x0008,
    HAS_TIME_LIMIT    = 0x0010,
    HAS_HARDWARE_ID   = 0x0020,
    HAS_USER_DATA     = 0x0040,
    SN_FLAGS_PADDING  = 0xFFFF,
};
enum VMProtectProductId : uint8_t {
    VPI_NOT_SPECIFIED = 0,
    VPI_LITE_WIN_PERSONAL = 1, VPI_LITE_WIN_COMPANY = 2,
    VPI_PROF_WIN_PERSONAL = 3, VPI_PROF_WIN_COMPANY = 4,
    VPI_ULTM_WIN_PERSONAL = 5, VPI_ULTM_WIN_COMPANY = 6,
    VPI_YEAR_PESONAL = 15, VPI_YEAR_COMPANY = 16,
};
enum InternalFileAction { faNone, faLoad, faRegister, faInstall };
enum OpenStatus { osSuccess, osOpenError, osInvalidFormat, osUnsupportedCPU,
                  osUnsupportedSubsystem, osUnknownFormat };
enum OperandSize { osByte = 1, osWord = 2, osDWord = 4, osQWord = 8 };
enum RuntimeOptions { roNone = 0, roBundler = 0x01, roRegistry = 0x02, roCreateNewBlock = 0x04 };
enum FileActionBits { FILE_LOAD = 1, FILE_REGISTER = 2, FILE_INSTALL = 4 };
static const size_t NOT_ID = static_cast<size_t>(-1);
class Data : public std::vector<uint8_t> {
public:
    void PushByte(uint8_t b) { push_back(b); }
    void PushWord(uint16_t v) { push_back((uint8_t)v); push_back((uint8_t)(v >> 8)); }
    void PushDWord(uint32_t v) {
        for (int i = 0; i < 4; ++i) push_back((uint8_t)(v >> (8 * i)));
    }
    void PushBuff(const void *p, size_t n) {
        const uint8_t *b = static_cast<const uint8_t *>(p);
        insert(end(), b, b + n);
    }
    void InsertBuff(size_t pos, const void *p, size_t n) {
        const uint8_t *b = static_cast<const uint8_t *>(p);
        insert(begin() + pos, b, b + n);
    }
    uint32_t ReadDWord(size_t pos) const {
        uint32_t v = 0;
        for (int i = 0; i < 4 && pos + i < size(); ++i)
            v |= (uint32_t)(*this)[pos + i] << (8 * i);
        return v;
    }
    void WriteDWord(size_t pos, uint32_t v) {
        if (pos + 4 > size()) resize(pos + 4, 0);
        for (int i = 0; i < 4; ++i) (*this)[pos + i] = (uint8_t)(v >> (8 * i));
    }
};
size_t Base64EncodeGetRequiredLength(size_t src_len);
void Base64Encode(const void *src, size_t src_len, char *dst, size_t dst_len);
size_t Base64DecodeGetRequiredLength(size_t src_len);
bool Base64Decode(const char *src, size_t src_len, void *dst, size_t &dst_len);
void Base64ToVector(const char *src, size_t src_len, std::vector<uint8_t> &dst);
std::string VectorToBase64(const std::vector<uint8_t> &src);
class SHA1 {
public:
    SHA1();
    void Input(const void *data, size_t len);
    const uint8_t *Result();
    size_t ResultSize() const { return 20; }
private:
    uint32_t h_[5]; uint8_t buf_[64]; size_t buflen_; uint64_t total_; uint8_t out_[20];
    void Block(const uint8_t *p);
};
class BigNumber {
public:
    BigNumber();
    BigNumber(const uint8_t *data, size_t len, bool invert = false);
    size_t size() const { return v_.size(); }
    bool operator<(const BigNumber &o) const;
    BigNumber modpow(const BigNumber &e, const BigNumber &m) const;
    uint8_t byte(size_t i) const { return i < v_.size() ? v_[i] : 0; }
private:
    std::vector<uint8_t> v_;
};
class TiXmlElement;
class TiXmlDocument {
public:
    bool LoadFile(const char *path);
    bool SaveFile(const char *path) const;
    TiXmlElement *FirstChildElement(const std::string &name) const;
    void LinkEndChild(TiXmlElement *child);
    std::vector<TiXmlElement *> children;
};
class TiXmlElement {
public:
    explicit TiXmlElement(const std::string &value) : value_(value), text_(""), cdata_(false) {}
    std::string Value() const { return value_; }
    void SetAttribute(const std::string &k, const std::string &v) { attrs_[k] = v; }
    void SetAttribute(const std::string &k, int v) { attrs_[k] = std::to_string(v); }
    void SetAttribute(const std::string &k, uint32_t v) { attrs_[k] = std::to_string(v); }
    void RemoveAttribute(const std::string &k) { attrs_.erase(k); }
    void QueryStringAttribute(const std::string &k, std::string *out) const;
    void QueryUnsignedAttribute(const std::string &k, unsigned int *out) const;
    void QueryBoolAttribute(const std::string &k, bool *out) const;
    const char *GetText() const { return text_.empty() ? nullptr : text_.c_str(); }
    void SetText(const std::string &t) { text_ = t; }
    void SetCDATA(bool v) { cdata_ = v; }
    bool cdata() const { return cdata_; }
    void Clear();
    void LinkEndChild(TiXmlElement *child) { child->parent_ = this; children.push_back(child); }
    TiXmlElement *parent() const { return parent_; }
    TiXmlElement *FirstChildElement(const std::string &name) const;
    TiXmlElement *NextSiblingElement(const std::string &name) const;
    std::vector<TiXmlElement *> children;
    std::map<std::string, std::string> attrs_;
private:
    std::string value_, text_;
    bool cdata_;
    TiXmlElement *parent_ = nullptr;
};
class IniFile {
public:
    explicit IniFile(const std::string &file_name);
    std::vector<std::string> ReadSection(const std::string &section, const std::string &key_prefix = "") const;
    std::string ReadString(const std::string &section, const std::string &key, const std::string &def = "") const;
    int ReadInt(const std::string &section, const std::string &key, int def = 0) const;
    uint64_t ReadInt64(const std::string &section, const std::string &key, uint64_t def = 0) const;
    bool ReadBool(const std::string &section, const std::string &key, bool def = false) const;
    std::string file_name() const { return file_name_; }
private:
    std::string file_name_;
    std::map<std::string, std::map<std::string, std::string> > data_;
};
class SettingsFile {
public:
    explicit SettingsFile(const std::string &file_name) : file_name_(file_name) {
        root_ = new TiXmlElement("Settings");
        root_->LinkEndChild(new TiXmlElement("Watermarks"));
        root_->LinkEndChild(new TiXmlElement("Templates"));
    }
    ~SettingsFile() { if (root_) { root_->Clear(); delete root_; } }
    TiXmlElement *watermarks_node() const { return root_->FirstChildElement("Watermarks"); }
    bool watermarks_node_created() const { return watermarks_node() != nullptr; }
    TiXmlElement *watermark_node(size_t id, bool create = false);
    size_t inc_watermark_id();
    TiXmlElement *root_node() const { return root_; }
    void Save() const { if (doc_) const_cast<TiXmlDocument *>(doc_)->SaveFile(file_name_.c_str()); }
    void set_document(TiXmlDocument *d) { doc_ = d; }
    std::string file_name() const { return file_name_; }
private:
    std::string file_name_;
    TiXmlElement *root_;
    TiXmlDocument *doc_ = nullptr;
};
class IObject {
public:
    virtual ~IObject() {}
    virtual void Notify(MessageType type, IObject *sender, const std::string &message = "") {
        (void)type; (void)sender; (void)message;
    }
    virtual int CompareWith(const IObject *) const { return 0; }
};
template <class T> class ObjectList {
public:
    ObjectList() {}
    virtual ~ObjectList() { items_.clear(); }
    size_t count() const { return items_.size(); }
    T *item(size_t i) const { return i < items_.size() ? items_[i] : nullptr; }
    int IndexOf(const T *p) const {
        for (size_t i = 0; i < items_.size(); ++i) if (items_[i] == p) return (int)i;
        return -1;
    }
    virtual void AddObject(T *p) { items_.push_back(p); }
    virtual void RemoveObject(T *p) {
        items_.erase(std::remove(items_.begin(), items_.end(), p), items_.end());
    }
    void clear() { items_.clear(); }
protected:
    std::vector<T *> items_;
};
class ILog {
public:
    virtual ~ILog() {}
    virtual void Notify(MessageType, IObject *, const std::string &) {}
    virtual void StartProgress(const std::string &, uint32_t) {}
    virtual void StepProgress(uint64_t, bool) {}
    virtual void EndProgress() {}
    virtual void set_arch_name(const std::string &) {}
};
class ICommand;
class IFunction;
class IArchitecture;
class IFolder;
class ICommand {
public:
    virtual ~ICommand() {}
    virtual void include_option(uint32_t) {}
    uint32_t value_ = 0;
    Data data_;
};
class IFolder : public IObject {
public:
    explicit IFolder(IFolder *owner, const std::string &name) : owner_(owner), name_(name) {}
    virtual ~IFolder() {}
    IFolder *owner() const { return owner_; }
    std::string name() const { return name_; }
    void set_name(const std::string &n) { name_ = n; }
    void set_read_only(bool v) { read_only_ = v; }
    bool read_only() const { return read_only_; }
    IFolder *Add(const std::string &n) { IFolder *f = new IFolder(this, n); children_.push_back(f); return f; }
    size_t count() const { return children_.size(); }
    IFolder *item(size_t i) const { return i < children_.size() ? children_[i] : nullptr; }
    std::vector<IFolder *> GetFolderList(bool) const { return children_; }
private:
    IFolder *owner_; std::string name_; bool read_only_ = false;
    std::vector<IFolder *> children_;
};
class IFunction {
public:
    explicit IFunction(uint64_t addr = 0) : address_(addr) {}
    virtual ~IFunction() {}
    uint64_t address() const { return address_; }
    void set_address(uint64_t a) { address_ = a; }
    std::string name() const { return name_; }
    void set_name(const std::string &n) { name_ = n; }
    uint64_t break_address() const { return break_address_; }
    void set_break_address(uint64_t a) { break_address_ = a; }
    uint32_t compilation_options() const { return compilation_options_; }
    void set_compilation_options(uint32_t o) { compilation_options_ = o; }
    CompilationType compilation_type() const { return compilation_type_; }
    void set_compilation_type(CompilationType t) { compilation_type_ = t; }
    bool need_compile() const { return need_compile_; }
    void set_need_compile(bool v) { need_compile_ = v; }
    int tag() const { return tag_; }
    void set_tag(int t) { tag_ = t; }
    IFolder *folder() const { return folder_; }
    void set_folder(IFolder *f) { folder_ = f; }
    Data hash() const { return hash_; }
    size_t count() const { return commands_.size(); }
    ICommand *AddCommand(uint32_t type, uint32_t value) {
        (void)type; commands_.push_back(new ICommand()); commands_.back()->value_ = value; return commands_.back();
    }
    ICommand *AddCommand(const Data &d) {
        commands_.push_back(new ICommand()); commands_.back()->data_ = d; return commands_.back();
    }
    ICommand *item(size_t i) const { return i < commands_.size() ? commands_[i] : nullptr; }
    void set_value(ICommand *c, uint32_t v) { if (c) c->value_ = v; }
    uint32_t value(const ICommand *c) const { return c ? c->value_ : 0; }
private:
    uint64_t address_ = 0, break_address_ = 0;
    std::string name_;
    uint32_t compilation_options_ = 0;
    CompilationType compilation_type_ = ctVirtualization;
    bool need_compile_ = true;
    int tag_ = -1;
    IFolder *folder_ = nullptr;
    Data hash_;
    std::vector<ICommand *> commands_;
};
class IArchitecture {
public:
    virtual ~IArchitecture() {}
    virtual bool visible() const { return true; }
    virtual std::string name() const { return "x86"; }
    virtual int type() const { return 0; }
};
class IFile {
public:
    explicit IFile(ILog *log = nullptr) : log_(log) {}
    virtual ~IFile() {}
    virtual OpenStatus Open(const std::string &, uint32_t, std::string *) { return osSuccess; }
    virtual size_t count() const { return 1; }
    virtual size_t visible_count() const { return 1; }
    virtual IArchitecture *item(size_t) const { return nullptr; }
    virtual IArchitecture *GetArchitectureByType(int) const { return nullptr; }
    virtual IFolder *folder_list() const { return nullptr; }
    virtual uint32_t disable_options() const { return 0; }
    virtual std::string format_name() const { return ""; }
    virtual std::string file_name() const { return ""; }
    virtual size_t size() const { return 0; }
    virtual size_t marker_count() const { return 0; }
    virtual IFolder *add_marker_folder(const std::string &) { return nullptr; }
    virtual IFile *Clone(const std::string &) const { return nullptr; }
    virtual bool Compile(void *) { return true; }
    void set_log(ILog *l) { log_ = l; }
protected:
    ILog *log_;
};
class RSA {
public:
    RSA();
    RSA(const std::vector<uint8_t> &public_exp, const std::vector<uint8_t> &private_exp,
        const std::vector<uint8_t> &modulus);
    ~RSA();
    bool Encrypt(Data &data);
    bool Decrypt(Data &data);
    bool CreateKeyPair(size_t key_length);
    std::vector<uint8_t> public_exp() const;
    std::vector<uint8_t> private_exp() const;
    std::vector<uint8_t> modulus() const;
private:
    BigNumber *private_exp_, *public_exp_, *modulus_;
    RSA(const RSA &); RSA &operator=(const RSA &);
};
struct LicenseDate {
    uint16_t Year; uint8_t Month, Day;
    LicenseDate(uint32_t value = 0) {
        Day = (uint8_t)(value & 0xff);
        Month = (uint8_t)((value >> 8) & 0xff);
        Year = (uint16_t)((value >> 16) & 0xffff);
    }
    LicenseDate(uint16_t y, uint8_t m, uint8_t d) : Year(y), Month(m), Day(d) {}
    uint32_t value() const { return ((uint32_t)Year << 16) | ((uint32_t)Month << 8) | Day; }
};
struct LicenseInfo {
    uint32_t Flags;
    std::string CustomerName, CustomerEmail;
    LicenseDate ExpireDate;
    std::string HWID;
    uint8_t RunningTimeLimit;
    LicenseDate MaxBuildDate;
    std::string UserData;
    LicenseInfo() : Flags(0), RunningTimeLimit(0) {}
};
class LicensingManager;
class Core;
class ProjectTemplate;
class ProjectTemplateManager;
class WatermarkManager;
class Watermark : public IObject {
public:
    using IObject::Notify;
    explicit Watermark(WatermarkManager *owner);
    Watermark(WatermarkManager *owner, const std::string &name, const std::string &value,
              size_t use_count, bool enabled);
    ~Watermark();
    size_t id() const { return id_; }
    void set_id(size_t v) { id_ = v; }
    std::string name() const { return name_; }
    bool enabled() const { return enabled_; }
    std::string value() const { return value_; }
    size_t use_count() const { return use_count_; }
    std::vector<uint8_t> dump() const { return dump_; }
    std::vector<uint8_t> mask() const { return mask_; }
    void set_name(const std::string &name);
    void set_value(const std::string &value);
    void set_enabled(bool value);
    void Compile();
    bool SearchByte(uint8_t value);
    void inc_use_count();
    void InitSearch() { pos_.clear(); }
    void ReadFromIni(IniFile &file, size_t id);
    void ReadFromNode(TiXmlElement *node);
    void SaveToNode(TiXmlElement *node);
    void SaveToFile(SettingsFile &file);
    void DeleteFromFile(SettingsFile &file);
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    static bool AreSimilar(const std::string &v1, const std::string &v2);
    static bool SymbolsMatch(char v1, char v2);
private:
    WatermarkManager *owner_;
    size_t id_, use_count_;
    std::string name_, value_;
    bool enabled_;
    std::vector<uint8_t> dump_, mask_;
    std::vector<size_t> pos_;
};
class WatermarkManager : public IObject, public ObjectList<Watermark> {
public:
    using IObject::Notify;
    explicit WatermarkManager(Core *owner);
    Watermark *Add(const std::string name, const std::string value, size_t use_count = 0, bool enabled = true);
    Watermark *GetWatermarkByName(const std::string &name);
    void InitSearch() const;
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    void ReadFromIni(const std::string &file_name);
    void ReadFromFile(SettingsFile &file);
    void SaveToFile(SettingsFile &file);
    void RemoveObject(Watermark *watermark);
    std::string CreateValue() const;
    Watermark *GetWatermarkByValue(const std::string &value) const;
    bool IsUniqueWatermark(const std::string &value) const;
private:
    Core *owner_;
};
enum SerialNumberChunk {
    SERIAL_CHUNK_VERSION = 0x01, SERIAL_CHUNK_USER_NAME = 0x02, SERIAL_CHUNK_EMAIL = 0x03,
    SERIAL_CHUNK_HWID = 0x04, SERIAL_CHUNK_EXP_DATE = 0x05, SERIAL_CHUNK_RUNNING_TIME_LIMIT = 0x06,
    SERIAL_CHUNK_PRODUCT_CODE = 0x07, SERIAL_CHUNK_USER_DATA = 0x08, SERIAL_CHUNK_MAX_BUILD = 0x09,
    SERIAL_CHUNK_END = 0xFF,
};
class License : public IObject {
public:
    using IObject::Notify;
    License(LicensingManager *owner, LicenseDate date, const std::string &customer_name,
            const std::string &customer_email, const std::string &order_ref,
            const std::string &comments, const std::string &serial_number, bool blocked);
    ~License();
    std::string customer_name() const { return customer_name_; }
    std::string customer_email() const { return customer_email_; }
    std::string order_ref() const { return order_ref_; }
    std::string comments() const { return comments_; }
    std::string serial_number() const { return serial_number_; }
    bool blocked() const { return blocked_; }
    LicenseDate date() const { return date_; }
    void GetHash(uint8_t hash[20]);
    void set_customer_name(const std::string &v);
    void set_customer_email(const std::string &v);
    void set_order_ref(const std::string &v);
    void set_date(LicenseDate v);
    void set_comments(const std::string &v);
    void set_blocked(bool v);
    LicenseInfo *info();
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
private:
    LicensingManager *owner_;
    LicenseDate date_;
    std::string customer_name_, customer_email_, order_ref_, comments_, serial_number_;
    bool blocked_;
    LicenseInfo *info_;
};
class LicensingManager : public IObject, public ObjectList<License> {
public:
    using IObject::Notify;
    explicit LicensingManager(Core *owner = nullptr);
    bool GetLicenseData(Data &data) const;
    void clear();
    bool Open(const std::string &file_name);
    bool Save();
    bool SaveAs(const std::string &file_name);
    bool empty() const { return algorithm_ == alNone; }
    uint64_t product_code() const;
    bool Init(size_t key_len);
    bool set_rsa_parameters(const std::vector<uint8_t> &pub, const std::vector<uint8_t> &priv,
                            const std::vector<uint8_t> &mod, uint16_t bits,
                            const std::vector<uint8_t> &product_code);
    Algorithm algorithm() const { return algorithm_; }
    uint16_t bits() const { return bits_; }
    std::vector<uint8_t> public_exp() const { return public_exp_; }
    std::vector<uint8_t> private_exp() const { return private_exp_; }
    std::vector<uint8_t> modulus() const { return modulus_; }
    std::vector<uint8_t> hash() const;
    std::string activation_server() const { return activation_server_; }
    void set_activation_server(const std::string &v) { activation_server_ = v; }
    void set_build_date(uint32_t v) { build_date_ = v; }
    std::string GenerateSerialNumber(const LicenseInfo &info);
    bool DecryptSerialNumber(const std::string &serial_number, LicenseInfo &license_info);
    License *Add(LicenseDate date, const std::string &customer_name, const std::string &customer_email,
                 const std::string &order_ref, const std::string &comments,
                 const std::string &serial_number, bool blocked);
    License *GetLicenseBySerialNumber(const std::string &serial_number);
    bool CompareParameters(const LicensingManager &manager) const;
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    void AddObject(License *license);
    void RemoveObject(License *license);
private:
    void changed();
    Core *owner_;
    std::string file_name_;
    Algorithm algorithm_;
    uint16_t bits_;
    std::vector<uint8_t> public_exp_, private_exp_, modulus_, product_code_;
    std::string activation_server_;
    uint32_t build_date_;
};
class FileManager;
class FileStream;
class FileFolder : public IObject, public ObjectList<FileFolder> {
public:
    using IObject::Notify;
    explicit FileFolder(FileFolder *owner, const std::string &name);
    FileFolder(FileFolder *owner, const FileFolder &src);
    virtual ~FileFolder();
    FileFolder *Clone(FileFolder *owner) const;
    FileFolder *Add(const std::string &name);
    std::string name() const { return name_; }
    FileFolder *owner() const { return owner_; }
    void set_name(const std::string &name);
    void set_owner(FileFolder *owner);
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    std::string id() const;
    FileFolder *GetFolderById(const std::string &id) const;
    void WriteEntry(IFunction &func);
    void WriteName(IFunction &func, uint64_t image_base, uint32_t key);
    void changed();
private:
    FileFolder *owner_;
    std::string name_;
    size_t entry_offset_;
};
class FileFolderList : public FileFolder {
public:
    using IObject::Notify;
    explicit FileFolderList(FileManager *owner);
    FileFolderList(FileManager *owner, const FileFolderList &src);
    FileFolderList *Clone(FileManager *owner) const;
    std::vector<FileFolder *> GetFolderList() const;
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    FileManager *owner() const { return owner_; }
private:
    FileManager *owner_;
};
class FileStream {
public:
    bool Open(const std::string &name, uint32_t mode);
    void Close();
    size_t Size() const { return data_.size(); }
    void Read(void *dst, size_t n);
private:
    std::vector<uint8_t> data_; size_t pos_ = 0;
};
class InternalFile : public IObject {
public:
    using IObject::Notify;
    InternalFile(FileManager *owner, const std::string &name, const std::string &file_name,
                 InternalFileAction action, FileFolder *folder);
    ~InternalFile();
    std::string name() const { return name_; }
    std::string file_name() const { return file_name_; }
    std::string absolute_file_name() const;
    void set_name(const std::string &v);
    void set_file_name(const std::string &v);
    bool Open();
    void Close();
    virtual void WriteEntry(IFunction &func);
    virtual void WriteName(IFunction &func, uint64_t image_base, uint32_t key);
    virtual void WriteData(IFunction &func, uint64_t image_base, uint32_t key);
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    FileManager *owner() const { return owner_; }
    InternalFileAction action() const { return action_; }
    void set_action(InternalFileAction v);
    bool is_server() const { return action_ == faRegister || action_ == faInstall; }
    FileFolder *folder() const { return folder_; }
    void set_folder(FileFolder *v);
    size_t id() const;
    FileStream *stream() const { return stream_; }
private:
    FileManager *owner_;
    std::string name_, file_name_;
    InternalFileAction action_;
    FileStream *stream_;
    size_t entry_offset_;
    FileFolder *folder_;
};
class FileManager : public IObject, public ObjectList<InternalFile> {
public:
    using IObject::Notify;
    explicit FileManager(Core *owner);
    ~FileManager();
    void clear();
    bool need_compile() const { return need_compile_; }
    void set_need_compile(bool v);
    InternalFile *Add(const std::string &name, const std::string &file_name,
                      InternalFileAction action, FileFolder *folder);
    bool OpenFiles();
    void CloseFiles();
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    Core *owner() const { return owner_; }
    uint32_t GetRuntimeOptions() const;
    size_t server_count() const;
    FileFolderList *folder_list() const { return folder_list_; }
private:
    Core *owner_;
    bool need_compile_;
    FileFolderList *folder_list_;
};
class ProjectTemplate : public IObject {
public:
    using IObject::Notify;
    ProjectTemplate(ProjectTemplateManager *owner, const std::string &name, bool is_default = false);
    ProjectTemplate &operator=(const ProjectTemplate &);
    ~ProjectTemplate();
    void Reset();
    void ReadFromCore(const Core &core);
    void ReadFromNode(TiXmlElement *node);
    void SaveToNode(TiXmlElement *node) const;
    bool is_default() const { return is_default_; }
    void set_is_default(bool v) { is_default_ = v; }
    std::string name() const { return name_; }
    std::string display_name() const;
    uint32_t options() const { return options_; }
    std::string vm_section_name() const { return vm_section_name_; }
    std::string message(size_t idx) const;
    void set_name(const std::string &name);
    static std::string default_name() { return "(default)"; }
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    bool operator==(const ProjectTemplate &other) const;
    bool operator!=(const ProjectTemplate &other) const { return !operator==(other); }
private:
    void Init();
    ProjectTemplateManager *owner_;
    bool is_default_;
    uint32_t options_;
    std::string name_, vm_section_name_;
    std::string messages_[MESSAGE_COUNT];
};
class ProjectTemplateManager : public IObject, public ObjectList<ProjectTemplate> {
public:
    using IObject::Notify;
    explicit ProjectTemplateManager(Core *owner);
    void ReadFromFile(SettingsFile &file);
    void SaveToFile(SettingsFile &file) const;
    void Add(const std::string &name, const Core &core);
    void Notify(MessageType type, IObject *sender, const std::string &message = "") const;
    void RemoveObject(ProjectTemplate *pt);
private:
    Core *owner_;
};
struct CompileOptions {
    uint32_t flags;
    std::string section_name;
    uint32_t vm_flags;
    uint32_t vm_count;
    std::string messages[MESSAGE_COUNT];
    Watermark *watermark;
    void *script;
    IArchitecture **architecture;
    std::string hwid;
    LicensingManager *licensing_manager;
    FileManager *file_manager;
    CompileOptions() : flags(0), vm_flags(0), vm_count(0), watermark(nullptr), script(nullptr),
                       architecture(nullptr), licensing_manager(nullptr), file_manager(nullptr) {}
};
class Script : public IObject {
public:
    explicit Script(Core *owner) : owner_(owner), need_compile_(true), compiled_(false) {}
    bool Compile() {
        int depth = 0;
        for (char c : text_) {
            if (c == '{') ++depth;
            else if (c == '}') {
                --depth;
                if (depth < 0) return false;
            }
        }
        if (depth != 0) return false;
        compiled_ = true;
        need_compile_ = false;
        return true;
    }
    void DoAfterCompilation() { need_compile_ = false; compiled_ = false; }
    bool compiled() const { return compiled_; }
    void set_need_compile(bool v) { need_compile_ = v; }
    bool need_compile() const { return need_compile_; }
    void set_text(const std::string &v) { text_ = v; need_compile_ = true; compiled_ = false; }
    std::string text() const { return text_; }
    void clear() { text_.clear(); need_compile_ = true; compiled_ = false; }
    bool LoadFromFile(const std::string &path) {
        std::ifstream in(path, std::ios::binary);
        if (!in) return false;
        text_.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        need_compile_ = true;
        compiled_ = false;
        return true;
    }
private:
    Core *owner_; bool need_compile_; bool compiled_; std::string text_;
};
class Core : public IObject {
public:
    explicit Core(ILog *log = nullptr);
    virtual ~Core();
    bool Open(const std::string &file_name, const std::string &user_project_file_name = "",
              const std::string &user_licensing_params_file_name = "");
    bool Save();
    bool SaveAs(const std::string &file_name);
    void Close();
    bool Compile();
    uint32_t options() const { return options_; }
    std::string vm_section_name() const { return vm_section_name_; }
    std::string watermark_name() const { return watermark_name_; }
    IFile *input_file() const { return input_file_; }
    IFile *output_file() const { return output_file_; }
    ILog *log() const { return log_; }
    std::string input_file_name() const { return input_file_name_; }
    std::string output_file_name() const { return output_file_name_; }
    std::string hwid() const { return hwid_; }
    LicensingManager *licensing_manager() const { return licensing_manager_; }
    FileManager *file_manager() const { return file_manager_; }
    std::string license_data_file_name() const { return license_data_file_name_; }
    WatermarkManager *watermark_manager() const { return watermark_manager_; }
    ProjectTemplateManager *template_manager() const { return template_manager_; }
    Script *script() const { return script_; }
    std::string message(size_t type) const { return messages_[type]; }
    std::string project_file_name() const { return project_file_name_; }
    std::string project_path() const;
    std::string absolute_output_file_name() const;
    void set_options(uint32_t options);
    void include_option(ProjectOption option);
    void exclude_option(ProjectOption option);
    void set_vm_section_name(const std::string &v);
    void set_watermark_name(const std::string &v);
    void set_output_file_name(const std::string &v);
    void set_message(size_t type, const std::string &v);
    void set_hwid(const std::string &v);
    void set_license_data_file_name(const std::string &v);
    void set_activation_server(const std::string &v);
    void LoadFromTemplate(const ProjectTemplate &pt);
    void Notify(MessageType type, IObject *sender, const std::string &message = "");
    IArchitecture *input_architecture() const;
    static const char *copyright() { return "Copyright 2003-2026 VMProtect Software"; }
    static const char *edition() { return "VMProtect Ultimate"; }
    static const char *version();
    static const char *build();
    static bool check_license_edition(uint8_t product_id, uint32_t state);
    void set_input_file(IFile *f) { input_file_ = f; }
    void set_settings_file(SettingsFile *s) { settings_ = s; }
    bool load_project_xml(const char *p) { return LoadFromXML(p); }
private:
    bool LoadFromXML(const char *project_file_name);
    bool LoadFromIni(const char *project_file_name);
    void LoadDefaultFunctions();
    std::string default_output_file_name() const;
    std::string default_license_data_file_name() const;
    void *BeginCompileTransaction();
    void EndCompileTransaction(void *locked_file, bool commit);
    std::string project_file_name_, input_file_name_, output_file_name_;
    std::string vm_section_name_, watermark_name_, hwid_, license_data_file_name_;
    bool modified_ = false;
    IFile *input_file_ = nullptr, *output_file_ = nullptr;
    uint32_t options_ = 0, vm_options_ = 0;
    ProjectTemplateManager *template_manager_ = nullptr;
    std::string messages_[MESSAGE_COUNT];
    ILog *log_ = nullptr;
    Watermark *watermark_ = nullptr;
    WatermarkManager *watermark_manager_ = nullptr;
    Script *script_ = nullptr;
    IArchitecture *output_architecture_ = nullptr;
    LicensingManager *licensing_manager_ = nullptr;
    FileManager *file_manager_ = nullptr;
    SettingsFile *settings_ = nullptr;
};
std::string GetProjectFileName(std::string &exe_file_name);
uint32_t rotl32(uint32_t v, int n);
uint32_t AlignValue(uint32_t v, uint32_t a);
}
#endif
