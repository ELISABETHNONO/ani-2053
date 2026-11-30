 #ifndef NKREF_AUTOSAVE_MODIF_H
#define NKREF_AUTOSAVE_MODIF_H

#include "NKContainers/String/NkString.h"
#include "NKCore/NkTypes.h"

namespace nkref
{
    using nkentseu::NkString;
    using nkentseu::float32;

    class NkRefAutosaveModif
    {
    public:
        NkRefAutosaveModif(const NkString& documentPath, float32 interval)
            : m_documentPath(documentPath),
              m_interval(interval),
              m_elapsed(0.0f),
              m_modified(false)
        {
        }

        void Touch()
        {
            m_modified = true;
            m_elapsed = 0.0f;
        }

        bool Tick(float32 dt)
        {
            if (dt > 0.0f)
            {
                m_elapsed += dt;
            }

            return m_modified && m_elapsed >= m_interval;
        }

        void Saved()
        {
            m_modified = false;
            m_elapsed = 0.0f;
        }

        static NkString BackupPath(const NkString& documentPath)
        {
            if (documentPath.Empty())
            {
                return "planche-sans-nom.nkref.auto";
            }

            return documentPath + ".auto";
        }

    private:
        NkString m_documentPath;
        float32 m_interval;
        float32 m_elapsed;
        bool m_modified;
    };
}

#endif