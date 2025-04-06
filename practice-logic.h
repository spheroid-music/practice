struct params {
    string scaleType;
    string exerciseType;
    string polyphony;
    string structure;
    string cycle;
    string inversion;
    string voicing;
    string doubleLead;
    string shape;
    string playingOrder;
    string alternate;
    string scale;
};

params NewParams(params randParams) {
    params newParams = randParams;
    
    // Select Scale Type
    if (newParams.scaleType == "") {
        vector<string> scaleTypeOptions;
        scaleTypeOptions.push_back("Pentatonic Scales");
        scaleTypeOptions.push_back("Lydian Scales");
        if (scaleTypeOptions.size() > 0) {
            newParams.scaleType = scaleTypeOptions[(rand() % scaleTypeOptions.size())];
        }
    }

    // Select Exercise Type
    if (newParams.exerciseType == "") {
        vector<string> exerciseTypeOptions;
        exerciseTypeOptions.push_back("Simple Running");
        exerciseTypeOptions.push_back("Intervallic Running");
        exerciseTypeOptions.push_back("Intervals");
        // Reserve Voice Leading Exercises for Lydian Scales
        if (newParams.scaleType == "Lydian Scales") {
            exerciseTypeOptions.push_back("3-Part Voice Leading");
            exerciseTypeOptions.push_back("4-Part Voice Leading");
        }
        if (exerciseTypeOptions.size() > 0) {
            newParams.exerciseType = exerciseTypeOptions[(rand() % exerciseTypeOptions.size())];
        }
    }

    // Select Polyphony
    if (newParams.polyphony == "" && newParams.exerciseType != "Simple Running" && newParams.exerciseType != "Intervallic Running") {
        vector<string> polyphonyOptions = {"Monophonic", "Polyphonic"};
        if (polyphonyOptions.size() > 0) {
            newParams.polyphony = polyphonyOptions[(rand() % polyphonyOptions.size())];
        }
    }

    // Select Structure
    if (newParams.structure == "" && newParams.exerciseType != "Simple Running") {
        vector<string> structureOptions;
        // Not Applicable to Simple Running
        // Intervals
        if (newParams.exerciseType == "Intervallic Running" || newParams.exerciseType == "Intervals") {
            structureOptions.insert(end(structureOptions), {"3rds", "4ths", "5ths", "6ths", "7ths"});
            // Add 2nds if polyphonic
            if (newParams.polyphony == "Polyphonic") {
                structureOptions.push_back("2nds");
            }
            // Add 8ves if running
            if (newParams.exerciseType == "Intervallic Running") {
                structureOptions.push_back("8ves");
            }
        }
        // 3-Part Structures
        if (newParams.exerciseType == "3-Part Voice Leading") {
            structureOptions.insert(end(structureOptions), {"Triads", "7th no 3rd", "Shell", "3-Part 4ths", "3-Part Clusters"});
        }
        // 4-Part Structures
        if (newParams.exerciseType == "4-Part Voice Leading") {
            structureOptions.insert(end(structureOptions), {"7th Chords", "TBN I", "TBN II", "4-Part 4ths", "4-Part Clusters"});
        }
        if (structureOptions.size() > 0) {
            newParams.structure = structureOptions[(rand() % structureOptions.size())];
        }
    }

    // Select Inversion
    if (newParams.inversion == "" && (newParams.exerciseType == "3-Part Voice Leading" || newParams.exerciseType == "4-Part Voice Leading")) {
        vector<string> inversionOptions;
        inversionOptions.insert(end(inversionOptions), {"Root Position", "1st Inversion", "2nd Inversion"});
        if (newParams.exerciseType == "4-Part Voice Leading") {
            inversionOptions.push_back("3rd Inversion");
        }
        if (inversionOptions.size() > 0) {
            newParams.inversion = inversionOptions[(rand() % inversionOptions.size())];
        }
    }

    // Select Voicing
    if (newParams.voicing == "" && (newParams.exerciseType == "3-Part Voice Leading" || newParams.exerciseType == "4-Part Voice Leading")) {
        vector<string> voicingOptions;
        // 3-Part Structures
        if (newParams.exerciseType == "3-Part Voice Leading") {
            voicingOptions.insert(end(voicingOptions), {"Close", "Spread"});
        }
        // 4-Part Structures
        if (newParams.exerciseType == "4-Part Voice Leading") {
            voicingOptions.insert(end(voicingOptions), {"Close", "Drop 2", "Drop 3", "Drop 2+4", "Double Drop 2 Drop 4"});
        }
        if (voicingOptions.size() > 0) {
            newParams.voicing = voicingOptions[(rand() % voicingOptions.size())];
        }
    }

    // Select Double Lead
    if (newParams.doubleLead == "" && (newParams.exerciseType == "3-Part Voice Leading" || newParams.exerciseType == "4-Part Voice Leading")) {
        vector<string> doubleLeadOptions;
        // Exclude Polyphonic 4 Way Close and Drop 2
        if (((newParams.voicing == "Close" || newParams.voicing == "Drop 2") || newParams.polyphony == "Polyphonic" || newParams.exerciseType == "4-Part Voice Leading") == false) {
            if ((rand() % 2) == 1) {
                if (newParams.voicing == "Double Drop 2 Drop 4") {
                    doubleLeadOptions.push_back("Double Lead Double 4");
                }
                else {
                    doubleLeadOptions.push_back("Double Lead");
                }
            }
        }
        if (doubleLeadOptions.size() > 0) {
            newParams.doubleLead = doubleLeadOptions[(rand() % doubleLeadOptions.size())];
        }
    }

    // Select Cycle
    if (newParams.cycle == "" && newParams.exerciseType != "Simple Running" && newParams.exerciseType != "Intervals") {
        vector<string> cycleOptions;
        // Intervallic Running
        if (newParams.exerciseType == "Intervallic Running") {
            cycleOptions.insert(end(cycleOptions), {"2nds", "3rds", "4ths"});
        }
        // Voice Leading
        if (newParams.exerciseType == "3-Part Voice Leading" || newParams.exerciseType == "4-Part Voice Leading") {
            // 1/2 Chance for Normalcy
            if ((rand() % 2) == 1) {
                cycleOptions.insert(end(cycleOptions), {"2nds Up, 7ths Down"});
            }
            else {
                cycleOptions.insert(end(cycleOptions), {"2nds Down", "3rds", "4ths", "5ths", "6ths", "7ths Up"});
            }
        }
        if (cycleOptions.size() > 0) {
            newParams.cycle = cycleOptions[(rand() % cycleOptions.size())];
        }
    }

    // Select Shape
    if (newParams.shape == "") {
        vector<string> shapeOptions;
        // Lydian Scales
        if (newParams.scaleType == "Lydian Scales") {
            // Running
            if (newParams.exerciseType == "Simple Running" || newParams.exerciseType == "Intervallic Running") {
                shapeOptions.insert(end(shapeOptions), {"Unistring", "2-NPS", "3-NPS", "4-NPS", "Positions", "ORS"});
            }
            // Intervals
            if (newParams.exerciseType == "Intervals") {
                shapeOptions.insert(end(shapeOptions), {"Unistring", "2-NPS", "3-NPS", "4-NPS", "Positions", "ORS"});
            }
            // 3-Part Voice Leading
            if (newParams.exerciseType == "3-Part Voice Leading") {
                // Polyphonic
                if (newParams.polyphony == "Polyphonic") {
                    shapeOptions.insert(end(shapeOptions), {"Unistring", "2-NPS", "3-NPS", "4-NPS", "Positions", "ORS"});
                }
                // Monophonic
                else {
                    shapeOptions.insert(end(shapeOptions), {"Unistring", "3-NPS", "4-NPS", "Positions", "ORS"});
                    if (newParams.voicing == "Close" && newParams.doubleLead == "") {
                        shapeOptions.push_back("2-NPS");
                    }
                }
            }
            // 4-Part Voice Leading
            if (newParams.exerciseType == "4-Part Voice Leading") {
                // Polyphonic
                if (newParams.polyphony == "Polyphonic") {
                    shapeOptions.push_back("Unistring");
                    if (newParams.voicing == "Drop 2") {
                        shapeOptions.insert(end(shapeOptions), {"2-NPS", "3-NPS", "4-NPS", "Positions", "ORS"});
                    }
                }
                // Monophonic
                else {
                    shapeOptions.push_back("Unistring");
                    if (newParams.voicing == "Close" || newParams.voicing == "Drop 2") {
                        shapeOptions.insert(end(shapeOptions), {"3-NPS", "4-NPS", "Positions", "ORS"});
                    }
                }
            }
        }
        // Pentatonic Scales
        if (newParams.scaleType == "Pentatonic Scales") {
            shapeOptions.insert(end(shapeOptions), {"2-NPS", "3-NPS", "ORS"});
        }
        if (shapeOptions.size() > 0) {
            newParams.shape = shapeOptions[(rand() % shapeOptions.size())];
        }
    }

    // Select Playing Order
    if (newParams.playingOrder == "" && newParams.polyphony == "Monophonic" && (newParams.exerciseType == "3-Part Voice Leading" || newParams.exerciseType == "4-Part Voice Leading" || newParams.exerciseType == "Intervals")) {
        string playingOrder;
        int voices;
        // Determine number of voices
        if (newParams.exerciseType == "Intervals") {
            voices = 2;
        }
        if (newParams.exerciseType == "3-Part Voice Leading") {
            voices = 3;
        }
        if (newParams.exerciseType == "4-Part Voice Leading") {
            voices = 4;
        }
        if (newParams.doubleLead == "Double Lead") {
            voices++;
        }
        if (newParams.doubleLead == "Double Lead Double 4") {
            voices = voices + 2;
        }
        // Make each voice one member of a vector
        vector<int> voiceOptions;
        for (int i = 1; i <= voices; i++) {
            voiceOptions.push_back(i);
        }
        // Add doubles to their own vector
        int doublesAmount = rand() % voices;
        vector<int> doubles;
        vector<int> doublesCandidates = voiceOptions;
        for (int i = 0; i < doublesAmount; i++) {
            int selectedDouble = rand() % doublesCandidates.size();
            doubles.push_back(doublesCandidates[selectedDouble]);
            doublesCandidates.erase(doublesCandidates.begin() + selectedDouble);
        }
        // Shuffle voices into new vector
        vector<int> shuffledVoices;
        while (voiceOptions.size() > 0) {
            int shuffleCandidate = rand() % voiceOptions.size();
            shuffledVoices.push_back(voiceOptions[shuffleCandidate]);
            voiceOptions.erase(voiceOptions.begin() + shuffleCandidate);
        }
        // Add doubles to random position, checking to avoid consecutive doubles
        for (auto i: doubles) {
            int doublePosition = rand() % (shuffledVoices.size() + 1);
            // Check if prior element is the same
            if (doublePosition > 0) {
                if (i == shuffledVoices[doublePosition - 1]) {
                    doublePosition = (doublePosition + 1) % (shuffledVoices.size() + 1);
                }
            }
            // Check if following element is the same
            if (doublePosition < shuffledVoices.size()) {
                if (i == shuffledVoices[doublePosition]) {
                    if (doublePosition > 0) {
                        doublePosition--;
                    }
                    else {
                        doublePosition = shuffledVoices.size();
                    }
                }
            }
            // Insert double at position
            shuffledVoices.insert(shuffledVoices.begin() + doublePosition, i);
        }
        // Shuffle into string
        for (auto i: shuffledVoices) {
            playingOrder.append(to_string(i));
        }
        newParams.playingOrder = playingOrder;
    }

    // Select alternate
    if (newParams.alternate == "" && newParams.playingOrder != "" && newParams.exerciseType != "Intervals") {
        if (rand() % 2 == 1) {
            newParams.alternate = newParams.playingOrder;
            reverse(newParams.alternate.begin(), newParams.alternate.end());
        }
    }

    // Select scale
    if (newParams.scale == "") {
        vector<string> scaleOptions;
        // Lydian Scales
        if (newParams.scaleType == "Lydian Scales") {
            scaleOptions = {
                "Lydian",
                "Lydian #5",
                "Lydian #9",
                "Lydian #5 #9"
            };
        }
        // Pentatonic Scales
        if (newParams.scaleType == "Pentatonic Scales") {
            scaleOptions = {
                "Pentatonic",
                "Lydian Pentatonic",
                "Intertial Pentatonic"
            };
        }
        if (scaleOptions.size() > 0) {
            newParams.scale = scaleOptions[rand() % scaleOptions.size()];
        }
    }

    return newParams;
}

// Keys
vector<string> keys = {"A", "Bb", "B", "C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab"};
int keyProgress = 0;
string currentKey;
string newKey() {
    int i = rand() % (keys.size() - keyProgress);
    string selection = keys[i];
    cout << "Selected key: " << keys[i] << endl;
    keys.push_back(keys[i]);
    keys.erase(keys.begin() + i);
    keyProgress = (keyProgress + 1) % keys.size();
    cout << "Keys used: " << keyProgress << endl;
    return selection;
}

void textDisplay(params newParams, string key) {
    if (newParams.scaleType != "") { //All Good!
        cout << "Scale Type: " << newParams.scaleType << endl; 
    }
    if (newParams.scale != "") { //All Good!
        cout << "Scale: " << key << " " << newParams.scale << endl;
    }
    if (newParams.exerciseType != "") { //All Good!
        cout << "Exercise Type: " << newParams.exerciseType << endl;
    }
    if (newParams.polyphony != "") {
        cout << "Polyphony: " << newParams.polyphony << endl;
    }
    if (newParams.structure != "") { //All Good!
        cout << "Structure: " << newParams.structure << endl;
    }
    if (newParams.inversion != "") { //All Good!
        cout << "Inversion: " << newParams.inversion << endl;
    }
    if (newParams.voicing != "") { //All Good!
        cout << "Voicing: " << newParams.voicing;
        if (newParams.doubleLead != "") {
            cout << " " << newParams.doubleLead;
        }
        cout << endl;
    }
    if (newParams.cycle != "") {
        cout << "Cycle: " << newParams.cycle << endl;
    }
    if (newParams.shape != "") { //All Good!
        cout << "Shape: " << newParams.shape << endl;
    }
    if (newParams.playingOrder != "") {
        cout << "Playing Order: " << newParams.playingOrder;
        if (newParams.alternate != "") {
            cout << " | " << newParams.alternate;
        }
        cout << endl;
    }
}