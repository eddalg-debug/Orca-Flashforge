// AGPL-3.0. Inserted in Sidebar::Sidebar after the printer title.
{
    auto *row = new wxPanel(p->scrolled);
    auto *bar = new wxBoxSizer(wxHORIZONTAL);
    row->SetSizer(bar);
    row->Hide();
    scrolled_sizer->Add(row, 0, wxEXPAND | wxALL, FromDIP(4));
    auto active = []() {
        auto *bundle = wxGetApp().preset_bundle;
        if (!bundle) return false;
        const auto &cfg = bundle->printers.get_edited_preset().config;
        auto model = cfg.option<ConfigOptionString>("printer_model");
        auto ds = cfg.option<ConfigOptionFloats>("nozzle_diameter");
        return model && model->value == "Flashforge Creator 5" && ds && ds->values.size() == 4;
    };
    row->Bind(wxEVT_UPDATE_UI, [row,active](wxUpdateUIEvent &e) {
        bool visible = active();
        if (row->IsShown() != visible) {
            row->Show(visible);
            row->GetParent()->Layout();
        }
        e.Skip();
    });
    // Poll from the visible parent too, since hidden windows can skip UI updates.
    p->scrolled->Bind(wxEVT_UPDATE_UI, [row,active](wxUpdateUIEvent &e) {
        if (row->IsShown() != active()) {
            row->Show(active());
            row->GetParent()->Layout();
        }
        e.Skip();
    });
    const std::vector<double> sizes{0.25,0.4,0.6,0.8};
    for (int t=0; t<4; ++t) {
        auto *col = new wxBoxSizer(wxVERTICAL);
        auto *box = new wxChoice(row, wxID_ANY);
        for (auto label : {"0.25", "0.4", "0.6", "0.8"}) box->Append(label);
        col->Add(new wxStaticText(row,wxID_ANY,wxString::Format("T%d (mm)",t)),0,wxALIGN_CENTER_HORIZONTAL);
        col->Add(box,0,wxEXPAND);
        bar->Add(col,1,wxLEFT|wxRIGHT,FromDIP(2));
        box->Bind(wxEVT_UPDATE_UI,[active,box,t,sizes](wxUpdateUIEvent &e) {
            if (!active()) return;
            const auto &cfg = wxGetApp().preset_bundle->printers.get_edited_preset().config;
            double d = cfg.option<ConfigOptionFloats>("nozzle_diameter")->values[t];
            int index = wxNOT_FOUND;
            for (int i=0;i<4;++i) if (std::abs(d-sizes[i])<0.0001) index=i;
            if (box->GetSelection()!=index) box->SetSelection(index);
            e.Skip();
        });
        box->Bind(wxEVT_CHOICE,[active,t,sizes,parent](wxCommandEvent &e) {
            int i=e.GetSelection();
            if (!active() || i<0 || i>=4) return;
            auto *machine=wxGetApp().get_tab(Preset::TYPE_PRINTER);
            auto *process=wxGetApp().get_tab(Preset::TYPE_PRINT);
            if (!machine || !process) return;
            auto *bundle=wxGetApp().preset_bundle;
            DynamicPrintConfig mc=bundle->printers.get_edited_preset().config;
            DynamicPrintConfig pc=bundle->prints.get_edited_preset().config;
            auto d=mc.option<ConfigOptionFloats>("nozzle_diameter")->values;
            d[t]=sizes[i];
            std::vector<double> limits;
            for (double v:d) limits.push_back(v<0.3?0.14:v<0.5?0.28:v<0.7?0.42:0.48);
            double cap=*std::min_element(limits.begin(),limits.end());
            mc.set_key_value("nozzle_diameter",new ConfigOptionFloats(d));
            mc.set_key_value("max_layer_height",new ConfigOptionFloats(limits));
            mc.set_key_value("min_layer_height",new ConfigOptionFloats(std::vector<double>(4,0.08)));
            if (wxMessageBox("Apply nozzle change? This sets global line widths to 100% of nozzle diameter and limits first and regular layer heights to the shared range. Review object overrides and prime tower in Preview.", "Creator 5",wxYES_NO|wxICON_QUESTION,parent)!=wxYES) return;
            for (auto key: {"layer_height","initial_layer_print_height"}) {
                auto h=pc.option<ConfigOptionFloat>(key);
                if (h) pc.set_key_value(key,new ConfigOptionFloat(std::max(0.08,std::min(h->value,cap))));
            }
            for (auto key: {"line_width","initial_layer_line_width","outer_wall_line_width","inner_wall_line_width","top_surface_line_width","sparse_infill_line_width","internal_solid_infill_line_width","support_line_width"})
                if (pc.has(key)) pc.set_key_value(key,new ConfigOptionFloatOrPercent(100.,true));
            process->load_config(pc);
            machine->load_config(mc);
            parent->on_config_change(bundle->full_config());
        });
    }
}
