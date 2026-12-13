#include "breadcrumbs.hpp"

BreadcrumbComponent::BreadcrumbComponent(
  const std::vector<std::string>& initial_entries,
  std::function<void(int)> on_select)
  : on_select_(on_select) {
  
  breadcrumb_container_ = ftxui::Container::Horizontal({});
  Add(breadcrumb_container_); 

  SetEntries(initial_entries);
}

void BreadcrumbComponent::SetEntries(const std::vector<std::string>& new_entries) {
  entries_ = new_entries;
  breadcrumb_container_->DetachAllChildren();
  for (size_t i = 0; i < entries_.size(); ++i) {
    auto button = ftxui::Button(entries_[i], [this, i]() {
      if (on_select_) {
        on_select_(static_cast<int>(i));
      }
    }, MakeFlatButtonOption());
    breadcrumb_container_->Add(button);
  }
}

ftxui::Element BreadcrumbComponent::OnRender() {
  std::vector<ftxui::Element> elements;
  size_t num_children = breadcrumb_container_->ChildCount();
  for (size_t i = 0; i < num_children; ++i) {
    elements.push_back(breadcrumb_container_->ChildAt(i)->Render());
    if (i < num_children - 1) {
      elements.push_back(ftxui::text(" > ") | ftxui::dim);
    }
  }
  return ftxui::hbox(elements);
}

ftxui::ButtonOption BreadcrumbComponent::MakeFlatButtonOption() const {
  ftxui::ButtonOption flat_button_option;
  flat_button_option.transform = [](const ftxui::EntryState& state) {
    auto element = ftxui::text(state.label);
    if (state.focused) {
      (element |= ftxui::bold) |= ftxui::underlined;
    }
    if (state.active) {
      element |= ftxui::inverted;
    }
    return element;
  };
  return flat_button_option;
}
