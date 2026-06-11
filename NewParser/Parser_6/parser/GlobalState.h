#pragma once
#pragma message( __FILE__ " included")

//#include <vector>

class CFormulaTreeBase;
class CPlugInManager;
class ModuleOutputReference;

namespace prophet_parser {

    struct global_state
    {
        int recursive_open_count = 0;
        int max_recursive_open_count = 0;
        int line_count = 0;
        int bracket_count = 0;
        //std::vector<CFormulaTreeBase*> nodes;

		const ModuleOutputReferenceBag* module_outputs = nullptr;
		const CPlugInManager* plugin_manager = nullptr;
    };

}
