#ifndef GUI_HPP
#define GUI_HPP

#include "imgui.h"

namespace dnqol {
	class gui {
	public:
		gui(const char* t_Title, bool* t_Open, ImGuiWindowFlags t_Flags) 
		: m_Title(t_Title), m_Open(t_Open), m_Flags(t_Flags) {
			ImGui::Begin(m_Title, m_Open, m_Flags);
		}
		~gui() noexcept {
			ImGui::End();
		}
		gui(const gui&) = delete;
		gui operator=(const gui&) = delete;
	private:
		const char* m_Title;
		bool* m_Open;
		ImGuiWindowFlags m_Flags;
	};
}

#endif /* GUI_HPP */ 