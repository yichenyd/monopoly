module board;
import academicbuilding;
import residence;
import gym;
import unownable;
using namespace std;

Board::Board() {
  squares.resize(40);
  
  // *** AcademicBuilding ***
  // Parameters: name, index, purchaseCost, monopolyBlock, improvementCost, tuition, boardptr
  squares[1] = make_shared<AcademicBuilding>("AL", 1, 40, "Arts1", 50, vector<int>{2, 10, 30, 90, 160, 250}, this);
  squares[3] = make_shared<AcademicBuilding>("ML", 3, 60, "Arts1", 50, vector<int>{4, 20, 60, 180, 320, 450}, this);
  squares[6] = make_shared<AcademicBuilding>("ECH", 6, 100, "Arts2", 50, vector<int>{6, 30, 90, 270, 400, 550}, this);
  squares[8] = make_shared<AcademicBuilding>("PAS", 8, 100, "Arts2", 50, vector<int>{6, 30, 90, 270, 400, 550}, this);
  squares[9] = make_shared<AcademicBuilding>("HH", 9, 120, "Arts2", 50, vector<int>{8, 40, 100, 300, 450, 600}, this);
  squares[11] = make_shared<AcademicBuilding>("RCH", 11, 140, "Eng", 100, vector<int>{10, 50, 150, 450, 625, 750}, this);
  squares[13] = make_shared<AcademicBuilding>("DWE", 13, 140, "Eng", 100, vector<int>{10, 50, 150, 450, 625, 750}, this);
  squares[14] = make_shared<AcademicBuilding>("CPH", 14, 160, "Eng", 100, vector<int>{12, 60, 180, 500, 700, 900}, this);
  squares[16] = make_shared<AcademicBuilding>("LHI", 16, 180, "Health", 100, vector<int>{14, 70, 200, 550, 750, 950}, this);
  squares[18] = make_shared<AcademicBuilding>("BMH", 18, 180, "Health", 100, vector<int>{14, 70, 200, 550, 750, 950}, this);
  squares[19] = make_shared<AcademicBuilding>("OPT", 19, 200, "Health", 100, vector<int>{16, 80, 220, 600, 800, 1000}, this);
  squares[21] = make_shared<AcademicBuilding>("EV1", 21, 220, "Env", 150, vector<int>{18, 90, 250, 700, 875, 1050}, this);
  squares[23] = make_shared<AcademicBuilding>("EV2", 23, 220, "Env", 150, vector<int>{18, 90, 250, 700, 875, 1050}, this);
  squares[24] = make_shared<AcademicBuilding>("EV3", 24, 240, "Env", 150, vector<int>{20, 100, 300, 750, 925, 1100}, this);
  squares[26] = make_shared<AcademicBuilding>("PHYS", 26, 260, "Sci1", 150, vector<int>{22, 110, 330, 800, 975, 1150}, this);
  squares[27] = make_shared<AcademicBuilding>("B1", 27, 260, "Sci1", 150, vector<int>{22, 110, 330, 800, 975, 1150}, this);
  squares[29] = make_shared<AcademicBuilding>("B2", 29, 280, "Sci1", 150, vector<int>{24, 120, 360, 850, 1025, 1200}, this);
  squares[31] = make_shared<AcademicBuilding>("EIT", 31, 300, "Sci2", 200, vector<int>{26, 130, 390, 900, 1100, 1275}, this);
  squares[32] = make_shared<AcademicBuilding>("ESC", 32, 300, "Sci2", 200, vector<int>{26, 130, 390, 900, 1100, 1275}, this);
  squares[34] = make_shared<AcademicBuilding>("C2", 34, 320, "Sci2", 200, vector<int>{28, 175, 500, 1000, 1200, 1400}, this);
  squares[37] = make_shared<AcademicBuilding>("MC", 37, 350, "Math", 200, vector<int>{35, 175, 500, 1100, 1300, 1500}, this);
  squares[39] = make_shared<AcademicBuilding>("DC", 39, 400, "Math", 200, vector<int>{50, 200, 600, 1400, 1700, 2000}, this);

    
  // *** Residence ***
  // Parameters: name, index, cost
  squares[5] = make_shared<Residence>("MKV", 5);
  squares[15] = make_shared<Residence>("UWP", 15);
  squares[25] = make_shared<Residence>("V1", 25);
  squares[35] = make_shared<Residence>("REV", 35);

  // *** Gym ***
  // Parameters: name, index, cost
  squares[12] = make_shared<Gym>("PAC", 12);
  squares[28] = make_shared<Gym>("CIF", 28);


  // *** Unownable Properties ***
  // Parameters: name, index
  squares[0] = make_shared<OSAP>("OSAP", 0);
  squares[2] = make_shared<SLC>("SLC", 2);
  squares[4] = make_shared<Tuition>("Tuition", 4);
  squares[7] = make_shared<NeedlesHall>("Needles Hall", 7);
  squares[10] = make_shared<TimsLine>("DC Tims", 10);
  squares[17] = make_shared<SLC>("SLC", 17);
  squares[20] = make_shared<GooseNesting>("Goose", 20);
  squares[22] = make_shared<NeedlesHall>("Needles Hall", 22);
  squares[30] = make_shared<GoToTims>("GoToTims", 30);
  squares[33] = make_shared<SLC>("SLC", 33);
  squares[36] = make_shared<NeedlesHall>("Needles Hall", 36);
  squares[38] = make_shared<CoopFee>("CoopFee", 38);
}

std::shared_ptr<Square> Board::getSquare(int index) {
    int safeIndex = (index % 40 + 40) % 40;   // although index is already assigned in positive values, this handles the edge cases where someone calls getSquare with negative index
    return squares[safeIndex];
}


const vector<shared_ptr<Square>>& Board::getSquares() const { // getter
    return squares;
}

