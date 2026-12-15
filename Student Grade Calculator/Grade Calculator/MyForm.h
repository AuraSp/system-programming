#pragma once
#include "Person.h"
#include "FileGenerator.h"
#include "ResultsWriter.h"
#include "StudentSorter.h"
#include "StudentSplitter.h"

#include <msclr/marshal_cppstd.h>
#include <vector>
#include <sstream>
#include <algorithm>
#include <chrono>


namespace $safeprojectname$ {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();

			sortComboBox->SelectedIndex = 0;
			containerComboBox->SelectedIndex = 0;
			strategyComboBox->SelectedIndex = 0;

			historyGrid->Columns->Add("students", "Students");
			historyGrid->Columns->Add("container", "Container");
			historyGrid->Columns->Add("strategy", "Strategy");
			historyGrid->Columns->Add("reading", "Reading (ms)");
			historyGrid->Columns->Add("sorting", "Sorting (ms)");
			historyGrid->Columns->Add("splitting", "Splitting (ms)");
			historyGrid->Columns->Add("total", "Total (ms)");

			//remove internal borders
			historyGrid->CellBorderStyle = DataGridViewCellBorderStyle::None;
			historyGrid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;

			//background
			historyGrid->DefaultCellStyle->BackColor = historyGrid->BackgroundColor;
			historyGrid->DefaultCellStyle->SelectionBackColor = historyGrid->BackgroundColor;
			historyGrid->ColumnHeadersDefaultCellStyle->BackColor = historyGrid->BackgroundColor;
			historyGrid->DefaultCellStyle->BackColor = Color::White;

			//remove blue selection
			historyGrid->DefaultCellStyle->SelectionBackColor = Color::White;
			historyGrid->DefaultCellStyle->SelectionForeColor = Color::Black;

			//column headers
			historyGrid->EnableHeadersVisualStyles = false;
			historyGrid->ColumnHeadersDefaultCellStyle->BackColor = Color::White;
			historyGrid->ColumnHeadersDefaultCellStyle->ForeColor = Color::Black;
			historyGrid->ColumnHeadersDefaultCellStyle->Font =
				gcnew System::Drawing::Font("Segoe UI", 9, FontStyle::Bold);

			//spacing
			historyGrid->RowTemplate->Height = 28;
			historyGrid->ColumnHeadersHeight = 35;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ openStudentFileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ saToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ saveResultsAsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ toolsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ generateStudentFileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ aboutToolStripMenuItem;
	private: System::Windows::Forms::OpenFileDialog^ openFileDialog1;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog1;
	private: System::Windows::Forms::Label^ inputLabel;
	private: System::Windows::Forms::Label^ resultsLabel;
	private: System::Windows::Forms::TextBox^ inputTextBox;
	private: System::Windows::Forms::TextBox^ resultsTextBox;
	private: System::Windows::Forms::GroupBox^ calculationGroup;
	private: System::Windows::Forms::RadioButton^ medianRadio;
	private: System::Windows::Forms::RadioButton^ averageRadio;
	private: System::Windows::Forms::Label^ sortLabel;
	private: System::Windows::Forms::ComboBox^ sortComboBox;
	private: System::Windows::Forms::ComboBox^ containerComboBox;
	private: System::Windows::Forms::Label^ containerLabel;
	private: System::Windows::Forms::Label^ strategyLabel;
	private: System::Windows::Forms::ComboBox^ strategyComboBox;
	private: System::Windows::Forms::Button^ calculateBtn;
	private: System::Windows::Forms::Label^ totalLabel;
	private: System::Windows::Forms::Label^ passedLabel;
	private: System::Windows::Forms::Label^ failedLabel;
	private: System::Windows::Forms::Label^ timeLabel;
	private: System::Windows::Forms::Label^ generateLabel;
	private: System::Windows::Forms::NumericUpDown^ studentCountInput;
	private: System::Windows::Forms::DataGridView^ historyGrid;
	private: System::Windows::Forms::Button^ clearHistoryBtn;




	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openStudentFileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->saToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->saveResultsAsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->toolsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->generateStudentFileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->aboutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openFileDialog1 = (gcnew System::Windows::Forms::OpenFileDialog());
			this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
			this->inputLabel = (gcnew System::Windows::Forms::Label());
			this->resultsLabel = (gcnew System::Windows::Forms::Label());
			this->inputTextBox = (gcnew System::Windows::Forms::TextBox());
			this->resultsTextBox = (gcnew System::Windows::Forms::TextBox());
			this->calculationGroup = (gcnew System::Windows::Forms::GroupBox());
			this->medianRadio = (gcnew System::Windows::Forms::RadioButton());
			this->averageRadio = (gcnew System::Windows::Forms::RadioButton());
			this->sortLabel = (gcnew System::Windows::Forms::Label());
			this->sortComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->containerComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->containerLabel = (gcnew System::Windows::Forms::Label());
			this->strategyLabel = (gcnew System::Windows::Forms::Label());
			this->strategyComboBox = (gcnew System::Windows::Forms::ComboBox());
			this->calculateBtn = (gcnew System::Windows::Forms::Button());
			this->totalLabel = (gcnew System::Windows::Forms::Label());
			this->passedLabel = (gcnew System::Windows::Forms::Label());
			this->failedLabel = (gcnew System::Windows::Forms::Label());
			this->timeLabel = (gcnew System::Windows::Forms::Label());
			this->generateLabel = (gcnew System::Windows::Forms::Label());
			this->studentCountInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->historyGrid = (gcnew System::Windows::Forms::DataGridView());
			this->clearHistoryBtn = (gcnew System::Windows::Forms::Button());
			this->menuStrip1->SuspendLayout();
			this->calculationGroup->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->studentCountInput))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->historyGrid))->BeginInit();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->fileToolStripMenuItem,
					this->toolsToolStripMenuItem, this->aboutToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1021, 24);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// fileToolStripMenuItem
			// 
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->openStudentFileToolStripMenuItem,
					this->saToolStripMenuItem, this->saveResultsAsToolStripMenuItem, this->exitToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
			this->fileToolStripMenuItem->Text = L"File";
			// 
			// openStudentFileToolStripMenuItem
			// 
			this->openStudentFileToolStripMenuItem->Name = L"openStudentFileToolStripMenuItem";
			this->openStudentFileToolStripMenuItem->Size = System::Drawing::Size(167, 22);
			this->openStudentFileToolStripMenuItem->Text = L"Open student file";
			this->openStudentFileToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::openStudentFileToolStripMenuItem_Click);
			// 
			// saToolStripMenuItem
			// 
			this->saToolStripMenuItem->Name = L"saToolStripMenuItem";
			this->saToolStripMenuItem->Size = System::Drawing::Size(167, 22);
			this->saToolStripMenuItem->Text = L"Save student data";
			this->saToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saToolStripMenuItem_Click);
			// 
			// saveResultsAsToolStripMenuItem
			// 
			this->saveResultsAsToolStripMenuItem->Name = L"saveResultsAsToolStripMenuItem";
			this->saveResultsAsToolStripMenuItem->Size = System::Drawing::Size(167, 22);
			this->saveResultsAsToolStripMenuItem->Text = L"Save results as...";
			this->saveResultsAsToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saveResultsAsToolStripMenuItem_Click);
			// 
			// exitToolStripMenuItem
			// 
			this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
			this->exitToolStripMenuItem->Size = System::Drawing::Size(167, 22);
			this->exitToolStripMenuItem->Text = L"Exit";
			this->exitToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::exitToolStripMenuItem_Click);
			// 
			// toolsToolStripMenuItem
			// 
			this->toolsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->generateStudentFileToolStripMenuItem });
			this->toolsToolStripMenuItem->Name = L"toolsToolStripMenuItem";
			this->toolsToolStripMenuItem->Size = System::Drawing::Size(47, 20);
			this->toolsToolStripMenuItem->Text = L"Tools";
			// 
			// generateStudentFileToolStripMenuItem
			// 
			this->generateStudentFileToolStripMenuItem->Name = L"generateStudentFileToolStripMenuItem";
			this->generateStudentFileToolStripMenuItem->Size = System::Drawing::Size(183, 22);
			this->generateStudentFileToolStripMenuItem->Text = L"Generate student file";
			this->generateStudentFileToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::generateStudentFileToolStripMenuItem_Click);
			// 
			// aboutToolStripMenuItem
			// 
			this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
			this->aboutToolStripMenuItem->Size = System::Drawing::Size(52, 20);
			this->aboutToolStripMenuItem->Text = L"About";
			this->aboutToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::aboutToolStripMenuItem_Click);
			// 
			// openFileDialog1
			// 
			this->openFileDialog1->FileName = L"openFileDialog1";
			// 
			// inputLabel
			// 
			this->inputLabel->AutoSize = true;
			this->inputLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->inputLabel->Location = System::Drawing::Point(20, 120);
			this->inputLabel->Name = L"inputLabel";
			this->inputLabel->Size = System::Drawing::Size(90, 20);
			this->inputLabel->TabIndex = 1;
			this->inputLabel->Text = L"Stuent data";
			// 
			// resultsLabel
			// 
			this->resultsLabel->AutoSize = true;
			this->resultsLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->resultsLabel->Location = System::Drawing::Point(480, 120);
			this->resultsLabel->Name = L"resultsLabel";
			this->resultsLabel->Size = System::Drawing::Size(60, 20);
			this->resultsLabel->TabIndex = 2;
			this->resultsLabel->Text = L"Results";
			// 
			// inputTextBox
			// 
			this->inputTextBox->BackColor = System::Drawing::Color::White;
			this->inputTextBox->Font = (gcnew System::Drawing::Font(L"Consolas", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->inputTextBox->Location = System::Drawing::Point(20, 150);
			this->inputTextBox->Multiline = true;
			this->inputTextBox->Name = L"inputTextBox";
			this->inputTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->inputTextBox->Size = System::Drawing::Size(430, 370);
			this->inputTextBox->TabIndex = 3;
			this->inputTextBox->WordWrap = false;
			// 
			// resultsTextBox
			// 
			this->resultsTextBox->BackColor = System::Drawing::Color::White;
			this->resultsTextBox->Font = (gcnew System::Drawing::Font(L"Consolas", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->resultsTextBox->Location = System::Drawing::Point(480, 150);
			this->resultsTextBox->Multiline = true;
			this->resultsTextBox->Name = L"resultsTextBox";
			this->resultsTextBox->ReadOnly = true;
			this->resultsTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->resultsTextBox->Size = System::Drawing::Size(520, 370);
			this->resultsTextBox->TabIndex = 4;
			this->resultsTextBox->WordWrap = false;
			// 
			// calculationGroup
			// 
			this->calculationGroup->Controls->Add(this->medianRadio);
			this->calculationGroup->Controls->Add(this->averageRadio);
			this->calculationGroup->Location = System::Drawing::Point(20, 35);
			this->calculationGroup->Name = L"calculationGroup";
			this->calculationGroup->Size = System::Drawing::Size(220, 70);
			this->calculationGroup->TabIndex = 5;
			this->calculationGroup->TabStop = false;
			this->calculationGroup->Text = L"Calculation method";
			// 
			// medianRadio
			// 
			this->medianRadio->AutoSize = true;
			this->medianRadio->Location = System::Drawing::Point(115, 30);
			this->medianRadio->Name = L"medianRadio";
			this->medianRadio->Size = System::Drawing::Size(70, 21);
			this->medianRadio->TabIndex = 1;
			this->medianRadio->Text = L"Median";
			this->medianRadio->UseVisualStyleBackColor = true;
			// 
			// averageRadio
			// 
			this->averageRadio->AutoSize = true;
			this->averageRadio->Checked = true;
			this->averageRadio->Location = System::Drawing::Point(12, 30);
			this->averageRadio->Name = L"averageRadio";
			this->averageRadio->Size = System::Drawing::Size(74, 21);
			this->averageRadio->TabIndex = 0;
			this->averageRadio->TabStop = true;
			this->averageRadio->Text = L"Average";
			this->averageRadio->UseVisualStyleBackColor = true;
			// 
			// sortLabel
			// 
			this->sortLabel->AutoSize = true;
			this->sortLabel->Location = System::Drawing::Point(260, 65);
			this->sortLabel->Name = L"sortLabel";
			this->sortLabel->Size = System::Drawing::Size(50, 17);
			this->sortLabel->TabIndex = 6;
			this->sortLabel->Text = L"Sort by";
			// 
			// sortComboBox
			// 
			this->sortComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->sortComboBox->FormattingEnabled = true;
			this->sortComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
				L"Name A-Z", L"Name Z-A", L"Final grade: lowest first",
					L"Final grade: highest first"
			});
			this->sortComboBox->Location = System::Drawing::Point(260, 90);
			this->sortComboBox->Name = L"sortComboBox";
			this->sortComboBox->Size = System::Drawing::Size(190, 25);
			this->sortComboBox->TabIndex = 7;
			// 
			// containerComboBox
			// 
			this->containerComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->containerComboBox->FormattingEnabled = true;
			this->containerComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Vector", L"List", L"Deque" });
			this->containerComboBox->Location = System::Drawing::Point(470, 90);
			this->containerComboBox->Name = L"containerComboBox";
			this->containerComboBox->Size = System::Drawing::Size(120, 25);
			this->containerComboBox->TabIndex = 8;
			// 
			// containerLabel
			// 
			this->containerLabel->AutoSize = true;
			this->containerLabel->Location = System::Drawing::Point(470, 65);
			this->containerLabel->Name = L"containerLabel";
			this->containerLabel->Size = System::Drawing::Size(64, 17);
			this->containerLabel->TabIndex = 9;
			this->containerLabel->Text = L"Container";
			// 
			// strategyLabel
			// 
			this->strategyLabel->AutoSize = true;
			this->strategyLabel->Location = System::Drawing::Point(610, 65);
			this->strategyLabel->Name = L"strategyLabel";
			this->strategyLabel->Size = System::Drawing::Size(106, 17);
			this->strategyLabel->TabIndex = 10;
			this->strategyLabel->Text = L"Splitting strategy";
			// 
			// strategyComboBox
			// 
			this->strategyComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->strategyComboBox->FormattingEnabled = true;
			this->strategyComboBox->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"Strategy 1", L"Strategy 2" });
			this->strategyComboBox->Location = System::Drawing::Point(610, 90);
			this->strategyComboBox->Name = L"strategyComboBox";
			this->strategyComboBox->Size = System::Drawing::Size(145, 25);
			this->strategyComboBox->TabIndex = 11;
			// 
			// calculateBtn
			// 
			this->calculateBtn->BackColor = System::Drawing::Color::DimGray;
			this->calculateBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->calculateBtn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->calculateBtn->ForeColor = System::Drawing::Color::White;
			this->calculateBtn->Location = System::Drawing::Point(775, 80);
			this->calculateBtn->Name = L"calculateBtn";
			this->calculateBtn->Size = System::Drawing::Size(135, 40);
			this->calculateBtn->TabIndex = 12;
			this->calculateBtn->Text = L"Calculate";
			this->calculateBtn->UseVisualStyleBackColor = false;
			this->calculateBtn->Click += gcnew System::EventHandler(this, &MyForm::calculateBtn_Click);
			// 
			// totalLabel
			// 
			this->totalLabel->AutoSize = true;
			this->totalLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Bold));
			this->totalLabel->Location = System::Drawing::Point(20, 545);
			this->totalLabel->Name = L"totalLabel";
			this->totalLabel->Size = System::Drawing::Size(111, 17);
			this->totalLabel->TabIndex = 13;
			this->totalLabel->Text = L"Total students: 0";
			// 
			// passedLabel
			// 
			this->passedLabel->AutoSize = true;
			this->passedLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Bold));
			this->passedLabel->Location = System::Drawing::Point(240, 545);
			this->passedLabel->Name = L"passedLabel";
			this->passedLabel->Size = System::Drawing::Size(65, 17);
			this->passedLabel->TabIndex = 14;
			this->passedLabel->Text = L"Passed: 0";
			// 
			// failedLabel
			// 
			this->failedLabel->AutoSize = true;
			this->failedLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->failedLabel->Location = System::Drawing::Point(440, 545);
			this->failedLabel->Name = L"failedLabel";
			this->failedLabel->Size = System::Drawing::Size(60, 17);
			this->failedLabel->TabIndex = 15;
			this->failedLabel->Text = L"Failed: 0";
			// 
			// timeLabel
			// 
			this->timeLabel->AutoSize = true;
			this->timeLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->timeLabel->Location = System::Drawing::Point(640, 545);
			this->timeLabel->Name = L"timeLabel";
			this->timeLabel->Size = System::Drawing::Size(131, 17);
			this->timeLabel->TabIndex = 16;
			this->timeLabel->Text = L"Processing time: 0 s";
			// 
			// generateLabel
			// 
			this->generateLabel->AutoSize = true;
			this->generateLabel->Location = System::Drawing::Point(260, 35);
			this->generateLabel->Name = L"generateLabel";
			this->generateLabel->Size = System::Drawing::Size(133, 17);
			this->generateLabel->TabIndex = 17;
			this->generateLabel->Text = L"Students to generate:";
			// 
			// studentCountInput
			// 
			this->studentCountInput->Location = System::Drawing::Point(420, 33);
			this->studentCountInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10000000, 0, 0, 0 });
			this->studentCountInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->studentCountInput->Name = L"studentCountInput";
			this->studentCountInput->Size = System::Drawing::Size(130, 25);
			this->studentCountInput->TabIndex = 18;
			this->studentCountInput->ThousandsSeparator = true;
			this->studentCountInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1000, 0, 0, 0 });
			// 
			// historyGrid
			// 
			this->historyGrid->AllowUserToAddRows = false;
			this->historyGrid->AllowUserToDeleteRows = false;
			this->historyGrid->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->historyGrid->BackgroundColor = System::Drawing::SystemColors::ControlLight;
			this->historyGrid->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->historyGrid->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->historyGrid->Location = System::Drawing::Point(20, 611);
			this->historyGrid->Name = L"historyGrid";
			this->historyGrid->ReadOnly = true;
			this->historyGrid->RowHeadersVisible = false;
			this->historyGrid->Size = System::Drawing::Size(980, 145);
			this->historyGrid->TabIndex = 19;
			// 
			// clearHistoryBtn
			// 
			this->clearHistoryBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->clearHistoryBtn->Location = System::Drawing::Point(890, 575);
			this->clearHistoryBtn->Name = L"clearHistoryBtn";
			this->clearHistoryBtn->Size = System::Drawing::Size(110, 30);
			this->clearHistoryBtn->TabIndex = 20;
			this->clearHistoryBtn->Text = L"Clear history";
			this->clearHistoryBtn->UseVisualStyleBackColor = true;
			this->clearHistoryBtn->Click += gcnew System::EventHandler(this, &MyForm::clearHistoryBtn_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 17);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::WhiteSmoke;
			this->ClientSize = System::Drawing::Size(1021, 811);
			this->Controls->Add(this->clearHistoryBtn);
			this->Controls->Add(this->historyGrid);
			this->Controls->Add(this->studentCountInput);
			this->Controls->Add(this->generateLabel);
			this->Controls->Add(this->timeLabel);
			this->Controls->Add(this->failedLabel);
			this->Controls->Add(this->passedLabel);
			this->Controls->Add(this->totalLabel);
			this->Controls->Add(this->calculateBtn);
			this->Controls->Add(this->strategyComboBox);
			this->Controls->Add(this->strategyLabel);
			this->Controls->Add(this->containerLabel);
			this->Controls->Add(this->containerComboBox);
			this->Controls->Add(this->sortComboBox);
			this->Controls->Add(this->sortLabel);
			this->Controls->Add(this->calculationGroup);
			this->Controls->Add(this->resultsTextBox);
			this->Controls->Add(this->inputTextBox);
			this->Controls->Add(this->resultsLabel);
			this->Controls->Add(this->inputLabel);
			this->Controls->Add(this->menuStrip1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->MainMenuStrip = this->menuStrip1;
			this->Margin = System::Windows::Forms::Padding(4);
			this->MinimumSize = System::Drawing::Size(800, 550);
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Student Grade Calculator";
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->calculationGroup->ResumeLayout(false);
			this->calculationGroup->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->studentCountInput))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->historyGrid))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion


private: System::Void openStudentFileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	openFileDialog1->Filter = "Text files (*.txt)|*.txt";

	if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		System::IO::StreamReader^ sr =
			gcnew System::IO::StreamReader(openFileDialog1->FileName);

		inputTextBox->Text = sr->ReadToEnd();

		sr->Close();
	}
}


	   template <typename Container>
	   void processStudents()
	   {
		   Person student;

		   auto start = std::chrono::steady_clock::now();

		   int method = averageRadio->Checked ? 1 : 2;

		   Container students;

		   array<String^>^ lines = inputTextBox->Lines; //reusing

		   for (int i = 1; i < lines->Length; i++) //i=1 skips heading
		   {
			   String^ line = lines[i];

			   if (String::IsNullOrWhiteSpace(line))
				   continue;

			   std::string nativeLine =
				   msclr::interop::marshal_as<std::string>(line); //converts .NET text into c++

			   Person student;

			   if (!student.readFromLine(nativeLine))
			   {
				   MessageBox::Show("Invalid student data on line " + (i + 1).ToString());
				   return;
			   }

			   student.calculate(method);
			   students.push_back(student);
		   }


		   auto readingEnd = std::chrono::steady_clock::now();

		   int sortChoice = sortComboBox->SelectedIndex;
		   sortStudents(students, sortChoice);

		   auto sortingEnd = std::chrono::steady_clock::now();


		   int total = static_cast<int>(students.size());

		   Container passed;
		   Container failed;

		   int strategy = strategyComboBox->SelectedIndex;

		   if (strategy == 0)
		   {
			   splitStrategy1(students, passed, failed);
		   }
		   else
		   {
			   splitStrategy2(students, failed);
			   passed.swap(students);
		   }

		   auto end = std::chrono::steady_clock::now();

		   double readingMs = std::chrono::duration<double, std::milli>(readingEnd - start).count();

		   double sortingMs = std::chrono::duration<double, std::milli>(sortingEnd - readingEnd).count();

		   double splittingMs = std::chrono::duration<double, std::milli>(end - sortingEnd).count();

		   double totalMs = std::chrono::duration<double, std::milli>(end - start).count();

		   double seconds =
			   std::chrono::duration<double>(end - start).count();

		   std::ostringstream output;

		   output << "PASSED STUDENTS\r\n\r\n";

		   for (const Person& student : passed)
		   {
			   output << student;
		   }

		   output << "\r\nFAILED STUDENTS\r\n\r\n";

		   for (const Person& student : failed)
		   {
			   output << student;
		   }

		   String^ results = gcnew String(output.str().c_str());

		   results = results->Replace("\r\n", "\n");
		   results = results->Replace("\n", "\r\n");

		   resultsTextBox->Text = results;

		   totalLabel->Text = "Total students: " + total.ToString();
		   passedLabel->Text = "Passed: " + passed.size().ToString();
		   failedLabel->Text = "Failed: " + failed.size().ToString();
		   timeLabel->Text = "Processing time: " + seconds.ToString("F6") + " s";

		   historyGrid->Rows->Add(gcnew array<Object^>{
			   total,
				   containerComboBox->Text,
				   strategyComboBox->Text,
				   readingMs.ToString("F3"),
				   sortingMs.ToString("F3"),
				   splittingMs.ToString("F3"),
				   totalMs.ToString("F3")
		   });
	   }

private: System::Void calculateBtn_Click(System::Object^ sender, System::EventArgs^ e) {
	int container = containerComboBox->SelectedIndex;

	switch (container)
	{
	case 0:
		processStudents<std::vector<Person>>();
		break;

	case 1:
		processStudents<std::list<Person>>();
		break;

	case 2:
		processStudents<std::deque<Person>>();
		break;
	}
}
private: System::Void saToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	saveFileDialog1->Filter = "Text files (*.txt)|*.txt";
	saveFileDialog1->FileName = "students.txt";

	if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		System::IO::StreamWriter^ sw =
			gcnew System::IO::StreamWriter(saveFileDialog1->FileName);

		sw->Write(inputTextBox->Text);
		sw->Close();
	}
}
private: System::Void saveResultsAsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	if (String::IsNullOrWhiteSpace(resultsTextBox->Text))
	{
		MessageBox::Show("Calculate results first.");
		return;
	}

	saveFileDialog1->Filter = "Text files (*.txt)|*.txt";
	saveFileDialog1->FileName = "results.txt";

	if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		System::IO::StreamWriter^ sw =
			gcnew System::IO::StreamWriter(saveFileDialog1->FileName);

		sw->Write(resultsTextBox->Text);
		sw->Close();
	}
}
private: System::Void generateStudentFileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	int studentCount = Decimal::ToInt32(studentCountInput->Value);

	saveFileDialog1->Filter = "Text files (*.txt)|*.txt";
	saveFileDialog1->FileName = "students-" + studentCount.ToString() + ".txt";

	if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		std::string filename =
			msclr::interop::marshal_as<std::string>(
				saveFileDialog1->FileName);

		bool success = generateStudentFile(filename, studentCount, 5);

		if (success)
			MessageBox::Show("Student file generated successfully.");
		else
			MessageBox::Show("Could not generate student file.");
	}
}
private: System::Void aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	MessageBox::Show(
		"Student Grade Calculator\n\n"
		"Author: Aura Spejeraite\n"
		"Organisation: VVK\n"
		"Version: 1.0\n\n"
		"Calculates student grades using average or median\n"
		"and separates students into passed and failed groups.",
		"About",
		MessageBoxButtons::OK,
		MessageBoxIcon::Information
	);
}
private: System::Void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}

private: System::Void clearHistoryBtn_Click(System::Object^ sender, System::EventArgs^ e) {
	historyGrid->Rows->Clear();
}

};
}
