#ifndef SINGLETON_H_
#define SINGLETON_H_
#include <memory>
#include <mutex>

template <class T>
class singleton
{
    // 类
    class Deleter
    {
    public:
        // 重载()运算符操作删除
        void operator()(T *p)
        {
            if (p)
            {
                delete p;
                p = nullptr;
            }
        }
    };

public:
    static std::shared_ptr<T> GetInstance()
    {
        std::unique_lock<std::mutex> lk(m_mux);
        if (!m_p_instance)
        {
            m_p_instance = std::shared_ptr<T>(new T(), Deleter());
        }
        return m_p_instance;
    }
    static void destory()
    {
        std::unique_lock<std::mutex> lk(m_mux);
        m_p_instance.reset();
    }

protected:
    static std::shared_ptr<T> m_p_instance;
    static std::mutex m_mux;
    singleton(void)
    {
    }
    ~singleton(void)
    {
    }
    singleton(const singleton &other) = delete;
    singleton &operator=(const singleton &other) = delete;
};

template <class T>
std::shared_ptr<T> singleton<T>::m_p_instance = nullptr;
template <class T>
std::mutex singleton<T>::m_mux;

#endif
