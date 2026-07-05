#include <Ather/Shortcuts/Shortcuts.hpp>

#include <gtest/gtest.h>

#include <vector>

using namespace Ather::Shortcuts;

namespace
{

ShortcutDefinition shortcut(std::string id,
                            std::string keySequence,
                            ShortcutContext context = ShortcutContext::Global,
                            int priority = 10)
{
    return ShortcutDefinition(ShortcutId(std::move(id)),
                              "Test Shortcut",
                              "Test shortcut description",
                              std::move(keySequence),
                              context,
                              "test.owner",
                              true,
                              priority);
}

class FakeShortcutBackend final : public IShortcutBackend
{
public:
    Ather::Core::Foundation::Result<void> start() override
    {
        started = true;
        return Ather::Core::Foundation::Result<void>::success();
    }

    void stop() noexcept override { started = false; }
    bool running() const noexcept override { return started; }

    Ather::Core::Foundation::Result<void> registerShortcut(const ShortcutDefinition& shortcut) override
    {
        registered.push_back(shortcut.shortcutId().value());
        return Ather::Core::Foundation::Result<void>::success();
    }

    Ather::Core::Foundation::Result<void> unregisterShortcut(const ShortcutId& shortcutId) override
    {
        unregistered.push_back(shortcutId.value());
        return Ather::Core::Foundation::Result<void>::success();
    }

    void setShortcutHandler(ShortcutBackendHandler handler) override
    {
        shortcutHandler = std::move(handler);
    }

    void simulate(std::string keySequence, ShortcutContext context)
    {
        if (shortcutHandler) {
            shortcutHandler(std::move(keySequence), context);
        }
    }

    bool started = false;
    std::vector<std::string> registered;
    std::vector<std::string> unregistered;
    ShortcutBackendHandler shortcutHandler;
};

} // namespace

TEST(ShortcutModelTest, ProvidesStableContextStrings)
{
    EXPECT_EQ(toString(ShortcutContext::Global), "global");
    EXPECT_EQ(toString(ShortcutContext::Application), "application");
    EXPECT_EQ(toString(ShortcutContext::Window), "window");
    EXPECT_EQ(shortcutContextFromString("window"), ShortcutContext::Window);
    EXPECT_EQ(shortcutContextFromString("unknown"), ShortcutContext::Global);
}

TEST(ShortcutModelTest, ValidatesShortcutIds)
{
    EXPECT_TRUE(ShortcutId("ather.shortcut.launcher.open").valid());
    EXPECT_FALSE(ShortcutId("").valid());
    EXPECT_FALSE(ShortcutId("bad id").valid());
}

TEST(ShortcutRegistryTest, RegistersAndEnumeratesShortcuts)
{
    ShortcutRegistry registry;
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.one", "Ctrl+1")));
    ASSERT_EQ(registry.count(), 1U);
    ASSERT_TRUE(registry.contains(ShortcutId("test.one")));
    ASSERT_TRUE(registry.shortcut(ShortcutId("test.one")).has_value());
    EXPECT_EQ(registry.shortcuts().front().keySequence(), "Ctrl+1");
}

TEST(ShortcutRegistryTest, RejectsDuplicateIds)
{
    ShortcutRegistry registry;
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.one", "Ctrl+1")));
    EXPECT_FALSE(registry.registerShortcut(shortcut("test.one", "Ctrl+2")));
}

TEST(ShortcutRegistryTest, RejectsConflictingGlobalShortcuts)
{
    ShortcutRegistry registry;
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.one", "Alt+Tab")));

    const auto conflicts = registry.conflictsFor(shortcut("test.two", "Alt+Tab"));
    ASSERT_EQ(conflicts.size(), 1U);
    EXPECT_EQ(conflicts.front().existingShortcutId(), ShortcutId("test.one"));
    EXPECT_FALSE(registry.registerShortcut(shortcut("test.two", "Alt+Tab")));
}

TEST(ShortcutRegistryTest, AllowsDifferentNonGlobalContexts)
{
    ShortcutRegistry registry;
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.application", "Ctrl+K", ShortcutContext::Application)));
    EXPECT_TRUE(registry.registerShortcut(shortcut("test.window", "Ctrl+K", ShortcutContext::Window)));
}

TEST(ShortcutRegistryTest, ResolvesHighestPriorityShortcut)
{
    ShortcutRegistry registry;
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.global", "Ctrl+K", ShortcutContext::Global, 10)));
    ASSERT_TRUE(registry.registerShortcut(shortcut("test.window", "Ctrl+L", ShortcutContext::Window, 20)));

    auto global = registry.resolve("Ctrl+K", ShortcutContext::Window);
    ASSERT_TRUE(global.has_value());
    EXPECT_EQ(global->shortcutId(), ShortcutId("test.global"));

    auto window = registry.resolve("Ctrl+L", ShortcutContext::Window);
    ASSERT_TRUE(window.has_value());
    EXPECT_EQ(window->shortcutId(), ShortcutId("test.window"));
}

TEST(ShortcutServiceTest, RegistersDefaultShortcuts)
{
    ShortcutService service;
    service.registerDefaultShortcuts();

    EXPECT_TRUE(service.registry().contains(ShortcutId("ather.shortcut.launcher.open")));
    EXPECT_TRUE(service.registry().contains(ShortcutId("ather.shortcut.task-switcher.next")));
    EXPECT_TRUE(service.registry().contains(ShortcutId("ather.shortcut.overlay.close")));
}

TEST(ShortcutServiceTest, DispatchesShortcutTriggers)
{
    ShortcutService service;
    service.registerDefaultShortcuts();

    std::string triggeredId;
    service.setTriggerHandler([&](const ShortcutTrigger& trigger) {
        triggeredId = trigger.shortcut().shortcutId().value();
    });

    auto trigger = service.dispatch("Alt+Tab", ShortcutContext::Global, "test");
    ASSERT_TRUE(trigger);
    EXPECT_EQ(trigger.value().shortcut().shortcutId(), ShortcutId("ather.shortcut.task-switcher.next"));
    EXPECT_EQ(triggeredId, "ather.shortcut.task-switcher.next");
}

TEST(ShortcutServiceTest, UsesBackendWithoutExposingBackendTypes)
{
    auto backend = std::make_shared<FakeShortcutBackend>();
    ShortcutService service(backend);

    ASSERT_TRUE(service.start());
    EXPECT_TRUE(backend->started);
    EXPECT_FALSE(backend->registered.empty());

    std::string triggeredId;
    service.setTriggerHandler([&](const ShortcutTrigger& trigger) {
        triggeredId = trigger.shortcut().shortcutId().value();
    });

    backend->simulate("Super+Q", ShortcutContext::Global);
    EXPECT_EQ(triggeredId, "ather.shortcut.quick-settings.open");

    service.stop();
    EXPECT_FALSE(backend->started);
}
