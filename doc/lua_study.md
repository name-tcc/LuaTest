# Lua学习路线进阶

## 推荐项目
1. Doriax Engine —— 最推荐先研究

优先级最高
项目地址： GitHub - doriaxengine/doriax

文档： Doriax Engine Documentation
这个项目很值得你研究，因为它不是简单地把 Lua 作为外挂脚本，而是支持 Lua 和 C++ 使用同一套引擎 API。

重点研究：
- C++ 对象如何暴露给 Lua。
- Lua 如何操作 C++ 的 ECS 对象。
- C++ 和 Lua 如何共享实体、组件及运行时状态。
- 脚本如何加载、执行和热重载。
- Lua 与 C++ 如何共用项目资源和生命周期。

2. Axmol Engine —— 学习成熟工程的脚本体系
项目地址： GitHub - axmolengine/axmol
成熟工程参考
C++ 与 Lua 长期共存的游戏引擎项目，值得研究其脚本 API 和跨平台工程组织。


Axmol 是从 Cocos2d-x 发展而来的跨平台 C++ 引擎。

我建议你重点研究：
- Lua API 注册机制。
- C++ 对象生命周期与 Lua GC 的关系。
- Lua 模块加载和管理。
- 脚本与原生模块之间的调用。
- Lua 扩展接口如何组织。
- 不同平台的 Lua 运行环境如何构建。
它特别适合学习一个重要问题：

3. Solarus —— 学习 C++ 核心与 Lua API 的边界

项目地址： Solarus 官方网站

特点： C++ 编写底层引擎，通过 Lua API 提供上层功能。


这个项目值得学习的不是 sol2 的具体用法，而是 API 设计思想：
- 哪些功能应该放在 C++。
- 哪些功能应该交给 Lua。
- 如何限制 Lua 对底层系统的访问。
- 如何设计稳定的 Lua API。
- 如何组织脚本之间的依赖。
对于你以后把 Lua 引入 ScopeX 的协议解码、采集流程和自动化测试，我认为这方面尤其重要。

4. Overload Technologies —— 学习现代 C++ 工程结构
项目地址： GitHub - Overload Technologies

它使用 C++20 和 Lua，具有编辑器、脚本系统、资源管理等功能。

虽然它目前不接受外部贡献，但源码仍有参考价值。

可以重点研究它的：
- Lua 与引擎对象的关联。
- 脚本系统与资源管理系统的组织。
- C++20 项目的模块划分。
- 脚本 API 的文档组织方式。
