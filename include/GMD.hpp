#pragma once

#include <optional>
#include <asp/fs/Path.hpp>
#include <Geode/Result.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/utils/cocos.hpp>
#include <Geode/binding/GJGameLevel.hpp>

#ifdef GEODE_IS_WINDOWS
    #ifdef HJFOD_GMDAPI_EXPORTING
        #define GMDAPI_DLL __declspec(dllexport)
    #else
        #define GMDAPI_DLL __declspec(dllimport)
    #endif
#else
    #define GMDAPI_DLL __attribute__((visibility("default")))
#endif

namespace gmd {
    class ImportGmdFile;
    class ExportGmdFile;

    enum class GmdFileType {
        Lvl,
        Gmd,
        Gmd2,
    };
    enum class GmdListFileType {
        Gmdl,
    };

    constexpr auto DEFAULT_GMD_TYPE = GmdFileType::Gmd;
    constexpr auto DEFAULT_GMD_LIST_TYPE = GmdListFileType::Gmdl;
    constexpr auto GMD2_VERSION = 1;

    constexpr const char* gmdTypeToString(GmdFileType type) {
        switch (type) {
            case GmdFileType::Lvl:  return "lvl";
            case GmdFileType::Gmd:  return "gmd";
            case GmdFileType::Gmd2: return "gmd2";
            default:                return nullptr;
        }
    }
    constexpr std::optional<GmdFileType> gmdTypeFromString(const char* type) {
        using geode::utils::hash;
        switch (hash(type)) {
            case hash("lvl"):  return GmdFileType::Lvl;
            case hash("gmd"):  return GmdFileType::Gmd;
            case hash("gmd2"): return GmdFileType::Gmd2;
            default:           return std::nullopt;
        }
    }

    constexpr const char* gmdListTypeToString(GmdListFileType type) {
        switch (type) {
            case GmdListFileType::Gmdl: return "gmdl";
            default:                    return nullptr;
        }
    }
    constexpr std::optional<GmdListFileType> gmdListTypeFromString(const char* type) {
        using geode::utils::hash;
        switch (hash(type)) {
            case hash("gmdl"): return GmdListFileType::Gmdl;
            default:           return std::nullopt;
        }
    }

    enum class GmdFileKind {
        None,
        Level,
        List,
    };
    GMDAPI_DLL GmdFileKind getGmdFileKind(asp::fs::PathView path);

    template<class T>
    class IGmdFile {
    protected:
        std::optional<GmdFileType> m_type;
    
    public:
        T& setType(GmdFileType type) {
            m_type = type;
            return *static_cast<T*>(this);
        }
    };

    class GMDAPI_DLL ImportGmdFile : public IGmdFile<ImportGmdFile> {
    protected:
        asp::fs::Path m_path;
        bool m_importSong = false;

        ImportGmdFile(asp::fs::Path path);

        geode::Result<std::string> getLevelData() const;

    public:
        static ImportGmdFile from(asp::fs::Path path);
        bool tryInferType();
        ImportGmdFile& inferType();
        ImportGmdFile& setImportSong(bool song);
        geode::Result<GJGameLevel*> intoLevel() const;
    };

    class GMDAPI_DLL ExportGmdFile : public IGmdFile<ExportGmdFile> {
    protected:
        GJGameLevel* m_level;
        bool m_includeSong = false;

        ExportGmdFile(GJGameLevel* level);

        geode::Result<std::string> getLevelData() const;

    public:
        static ExportGmdFile from(GJGameLevel* level);
        ExportGmdFile& setIncludeSong(bool song);
        geode::Result<geode::ByteVector> intoBytes() const;
        geode::Result<> intoFile(asp::fs::PathView path) const;
    };

    GMDAPI_DLL geode::Result<> exportLevelAsGmd(
        GJGameLevel* level,
        asp::fs::PathView to,
        GmdFileType type = DEFAULT_GMD_TYPE
    );

    GMDAPI_DLL geode::Result<GJGameLevel*> importGmdAsLevel(
        asp::fs::Path from
    );

    class GMDAPI_DLL ImportGmdList final {
    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;

        ImportGmdList(asp::fs::Path path);

    public:
        static ImportGmdList from(asp::fs::Path path);
        ~ImportGmdList();

        ImportGmdList& setType(GmdListFileType type);

        geode::Result<geode::Ref<GJLevelList>> intoList();
    };

    class GMDAPI_DLL ExportGmdList final {
    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;

        ExportGmdList(GJLevelList* list);

    public:
        static ExportGmdList from(GJLevelList* list);
        ~ExportGmdList();

        ExportGmdList& setType(GmdListFileType type);

        geode::Result<geode::ByteVector> intoBytes() const;
        geode::Result<> intoFile(asp::fs::PathView path) const;
    };

    GMDAPI_DLL geode::Result<> exportListAsGmd(
        GJLevelList* list,
        asp::fs::PathView to,
        GmdListFileType type = DEFAULT_GMD_LIST_TYPE
    );

    GMDAPI_DLL geode::Result<geode::Ref<GJLevelList>> importGmdAsList(
        asp::fs::Path from
    );
}
