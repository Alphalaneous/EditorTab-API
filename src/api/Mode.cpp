#define GEODE_DEFINE_EVENT_EXPORTS
#include "../../include/api/Mode.hpp"
#include "../../include/api/Editor.hpp"
#include "../../include/api/Tab.hpp"
#include "../../include/ui/EditorTab.hpp"
#include "../../include/ui/TabToggler.hpp"

#include <Geode/Geode.hpp>
#include "../hooks/EditorUI.hpp"

using namespace geode::prelude;

namespace alpha::editor_tabs {

struct Mode::Impl : public ZImpl<Mode::Impl> {
    std::string m_id = "";
    std::string m_currentTab = "";
    std::vector<std::shared_ptr<alpha::editor_tabs::Tab>> m_tabs{};
    std::unordered_set<alpha::editor_tabs::Tab*> m_hiddenTabs{};
};

void Mode::construct(geode::ZStringView ID) {
    m_impl = std::make_unique<Impl>();
    m_impl->get()->m_id = ID;
}

geode::ZStringView Mode::getID() {
    return m_impl->get()->m_id;
}

void Mode::show() {
    ETEditorUI::get()->switchMode(this);
}

alpha::editor_tabs::Tab* Mode::createTab(geode::ZStringView ID, alpha::editor_tabs::EditorTab* node, cocos2d::CCNode* icon, int priority) {
    auto tab = m_impl->get()->m_tabs.emplace_back(std::make_shared<Tab>(ID, node, icon, priority));
    tab.get()->setMode(this);

    auto editor = ETEditorUI::get();

    node->setZOrder(10);
    node->setVisible(false);
    node->setID(fmt::format("{}-tab-bar", ID));

    auto toggle = tab->getTabToggler();
    toggle->setID(fmt::format("{}-tab", ID));

    node->setTab(tab.get());
    
    if (editor->initialized()) {
        if (m_impl->get()->m_tabs.size() == 1) {
            m_impl->get()->m_currentTab = ID;
        }

        editor->addChild(node);

        node->setContentSize(alpha::editor_tabs::EditorTab::getAvailableSize());
        node->reloadAllItems();
        
        Tab::TabInitializedEvent(tab.get()).send();

        bool isActive = editor->getCurrentMode() == this;
        node->setVisible(isActive && m_impl->get()->m_currentTab == ID && !editor->m_uiHidden);

        if (isActive) {
            editor->m_tabsArray->addObject(toggle);
            editor->m_tabsMenu->addChild(toggle);
            editor->m_tabsMenu->updateLayout();
        }
    }

    return tab.get();
}

void Mode::hideTab(Tab* tab, bool hide) {
    auto editor = ETEditorUI::get();

    if (hide && !m_impl->get()->m_hiddenTabs.contains(tab)) {
        m_impl->get()->m_hiddenTabs.insert(tab);

        bool isCurrentTab = m_impl->get()->m_currentTab == tab->getID();

        if (isCurrentTab) {
            if (m_impl->get()->m_tabs.empty()) {
                switchTab("");
                return;
            }

            if (!previousTab()) {
                switchTab("");
            }
        }

        tab->getTabToggler()->removeFromParent();
        editor->m_tabsArray->removeObject(tab->getTabToggler());
        editor->m_tabsMenu->updateLayout();
    }
    else if (!hide && m_impl->get()->m_hiddenTabs.contains(tab)) {
        m_impl->get()->m_hiddenTabs.erase(tab);

        if (alpha::editor_tabs::getCurrentMode() == this) {
            editor->m_tabsMenu->addChild(tab->getTabToggler());
            editor->m_tabsArray->addObject(tab->getTabToggler());
            editor->m_tabsMenu->updateLayout();
        }
    }
}

void Mode::removeTab(geode::ZStringView ID) {
    removeTab(getTab(ID));
}

void Mode::removeTab(alpha::editor_tabs::Tab* tab) {
    if (!tab) return;

    auto editor = ETEditorUI::get();

    if (m_impl->get()->m_id == alpha::editor_tabs::Build) {
        editor->m_createButtonBars->removeObject(tab->getNode());
    }

    tab->getNode()->removeFromParent();
    tab->getTabToggler()->removeFromParent();

    bool isCurrentTab = m_impl->get()->m_currentTab == tab->getID();

    std::erase_if(m_impl->get()->m_tabs, [tab] (const std::shared_ptr<alpha::editor_tabs::Tab>& t) {
        return t.get() == tab;
    });

    m_impl->get()->m_hiddenTabs.erase(tab);

    editor->m_tabsMenu->updateLayout();

    if (isCurrentTab) {
        if (m_impl->get()->m_tabs.empty()) {
            switchTab("");
            return;
        }

        previousTab();
    }
}

Tab* Mode::getTab(geode::ZStringView ID) {
    auto it = std::find_if(m_impl->get()->m_tabs.begin(), m_impl->get()->m_tabs.end(), 
    [ID] (const std::shared_ptr<alpha::editor_tabs::Tab>& tab) {
        return tab && tab->getID() == ID;
    });

    return (it != m_impl->get()->m_tabs.end()) ? it->get() : nullptr;
}

Tab* Mode::getTabByNode(alpha::editor_tabs::EditorTab* node) {
    auto it = std::find_if(m_impl->get()->m_tabs.begin(), m_impl->get()->m_tabs.end(), 
    [node] (const std::shared_ptr<alpha::editor_tabs::Tab>& tab) {
        return tab && tab->getNode() == node;
    });

    return (it != m_impl->get()->m_tabs.end()) ? it->get() : nullptr;
}

Tab* Mode::getTabByIndex(unsigned int index) {
    if (index >= m_impl->get()->m_tabs.size()) return nullptr;
    return m_impl->get()->m_tabs[index].get();
}

Tab* Mode::getCurrentTab() {
    return getTab(m_impl->get()->m_currentTab);
}

Result<unsigned int> Mode::getTabIndex(ZStringView ID) {
    return getTabIndex(getTab(ID));
}

Result<unsigned int> Mode::getTabIndex(Tab* tab) {
    unsigned int idx = 0;
    for (const auto& tabInner : m_impl->get()->m_tabs) {
        if (tabInner.get() == tab) {
            return Ok(idx);
        }
        idx++;
    }

    return Err("Index not found for tab");}

std::span<const std::shared_ptr<Tab>> Mode::getAllTabs() {
    return m_impl->get()->m_tabs;
}

void Mode::switchTab(ZStringView ID) {
    switchTab(getTab(ID));
}

void Mode::switchTab(unsigned int index) {
    switchTab(getTabByIndex(index));
}

void Mode::switchTab(alpha::editor_tabs::Tab* tab) {
    auto editor = ETEditorUI::get();

    bool isActive = editor->getCurrentMode() == this && !editor->m_uiHidden;

    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->setVisible(false);
        tab->getTabToggler()->toggleTab(false);
    }

    auto oldTab = getCurrentTab();

    if (tab) {
        m_impl->get()->m_currentTab = tab->getID();

        if (isActive && oldTab != tab) {
            if (oldTab) {
                Tab::SwitchTabEvent(oldTab).send(false);
            }

            Tab::SwitchTabEvent(tab).send(true);
        }

        tab->getNode()->setVisible(isActive);
        tab->getTabToggler()->toggleTab(true);

        if (m_impl->get()->m_id == alpha::editor_tabs::Build) {
            editor->m_createButtonBar = tab->getNode();
        }

        if (isActive) {
            editor->m_selectedTab = getTabIndex(tab).unwrapOrDefault();
        }
    }
    else {
        m_impl->get()->m_currentTab = "";
        if (isActive) {
            editor->m_selectedTab = 0;
        }
    }
}

bool Mode::previousTab() {
    auto totalSize = m_impl->get()->m_tabs.size() - m_impl->get()->m_hiddenTabs.size();
    if (totalSize <= 1) return false;

    auto indexRes = getTabIndex(m_impl->get()->m_currentTab);
    if (!indexRes) return false;

    int index = indexRes.unwrap() - 1;
    if (index == -1) {
        index = m_impl->get()->m_tabs.size() - 1;
    }

    for (; m_impl->get()->m_hiddenTabs.contains(getTabByIndex(index)) && index >= 0; index--);

    switchTab(index);

    return true;
}

bool Mode::nextTab() {
    auto totalSize = m_impl->get()->m_tabs.size() - m_impl->get()->m_hiddenTabs.size();
    if (totalSize <= 1) return false;

    auto indexRes = getTabIndex(m_impl->get()->m_currentTab);
    if (!indexRes) return false;

    int index = indexRes.unwrap() + 1;
    if (index == m_impl->get()->m_tabs.size()) {
        index = 0;
    }

    for (; m_impl->get()->m_hiddenTabs.contains(getTabByIndex(index)) && index < m_impl->get()->m_tabs.size(); index++);

    switchTab(index);

    return true;
}

void Mode::hideMode() {
    auto editor = ETEditorUI::get();

    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->setVisible(false);

        auto toggle = tab->getTabToggler();
        toggle->toggleTab(false);
        toggle->removeFromParent();
        editor->m_tabsArray->removeObject(toggle);
    }

    editor->m_tabsMenu->updateLayout();
}

void Mode::showMode() {
    auto editor = ETEditorUI::get();

    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->setVisible(false);

        auto toggle = tab->getTabToggler();
        toggle->toggleTab(false);
        toggle->removeFromParent();

        if (!m_impl->get()->m_hiddenTabs.contains(tab.get())) {
            editor->m_tabsMenu->addChild(toggle);
            editor->m_tabsArray->addObject(toggle);
        }
    }

    auto tab = getCurrentTab();
    if (!tab && !m_impl->get()->m_tabs.empty()) {
        tab = m_impl->get()->m_tabs[0].get();
        switchTab(tab);
    }

    if (m_impl->get()->m_hiddenTabs.contains(tab)) {
        [&] {
            auto totalSize = m_impl->get()->m_tabs.size() - m_impl->get()->m_hiddenTabs.size();
            if (totalSize < 1) return;

            auto indexRes = getTabIndex(tab);
            if (!indexRes) return;

            int index = indexRes.unwrap() + 1;
            if (index == m_impl->get()->m_tabs.size()) {
                index = 0;
            }

            for (; m_impl->get()->m_hiddenTabs.contains(getTabByIndex(index)) && index < m_impl->get()->m_tabs.size(); index++);

            tab = getTabByIndex(index);
            switchTab(tab);
        }();
    }

    if (tab) {
        tab->getNode()->setVisible(!editor->m_uiHidden);
        tab->getTabToggler()->toggleTab(true);
    }

    editor->m_selectedTab = getTabIndex(tab).unwrapOrDefault();
    editor->m_tabsMenu->updateLayout();
}

void Mode::updateToggles() {
    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getTabToggler()->toggleTab(false);
    }

    auto tab = getCurrentTab();
    if (tab) {
        tab->getTabToggler()->toggleTab(true);
    }
}

void Mode::setupTabs() {
    auto editor = ETEditorUI::get();

    for (const auto& tab : m_impl->get()->m_tabs) {
        auto node = tab->getNode();
        node->setContentSize(alpha::editor_tabs::EditorTab::getAvailableSize());

        editor->addChild(node);

        tab->getNode()->reloadAllItems();
        Tab::TabInitializedEvent(tab.get()).send();
    }
}

void Mode::removeAllTabs() {
    auto editor = ETEditorUI::get();
    
    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->removeFromParent();
        tab->getTabToggler()->removeFromParent();
    }

    m_impl->get()->m_tabs.clear();
    m_impl->get()->m_hiddenTabs.clear();
}

void Mode::reloadAllTabs() {
    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->reloadAllItems();
    }
}

void Mode::updateTabSizes(int rows, int columns) {
    for (const auto& tab : m_impl->get()->m_tabs) {
        tab->getNode()->updateTabSize(rows, columns);
    }
}

void Mode::removeSelf() {
    ETEditorUI::get()->removeMode(this);
}

}