/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011 OpenFOAM Foundation
    Copyright (C) 2016 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Global
    Update boundary conditions

Description
    U and Uinertial boundary conditions are updated at each time step to account for rotating ref frame.

\*---------------------------------------------------------------------------*/

//U_nonInertial BC update//
const label& patchIDTank  = mesh.boundaryMesh().findPatchID("fishTank");
const label& patchIDTop = mesh.boundaryMesh().findPatchID("top");
//const label& patchIDBottom  = mesh.boundaryMesh().findPatchID("bottom");


fixedValueFvPatchField<vector>& V_tank =
                        refCast<fixedValueFvPatchField<vector>>(U.boundaryFieldRef()[patchIDTank]);
fixedValueFvPatchField<vector>& V_top =
                        refCast<fixedValueFvPatchField<vector>>(U.boundaryFieldRef()[patchIDTop]);
//fixedValueFvPatchField<vector>& V_bottom =
  //                      refCast<fixedValueFvPatchField<vector>>(U.boundaryFieldRef()[patchIDBottom]);

// Access the face center positions for each patch
const vectorField& Cf_tank = mesh.Cf().boundaryField()[patchIDTank];
const vectorField& Cf_top = mesh.Cf().boundaryField()[patchIDTop];
//const vectorField& Cf_bottom = mesh.Cf().boundaryField()[patchIDBottom];

                forAll(V_tank, ii)
                {
                        V_tank[ii] = (Cf_tank[ii]) ^ myVector.value();
                }
                forAll(V_top, ii)
                {
                        V_top[ii] = (Cf_top[ii]) ^ myVector.value();
                }

  //              forAll(V_bottom, ii)
    //            {
      //                  V_bottom[ii] = (Cf_bottom[ii]) ^ myVector.value();
        //        }
//U_inertial BC update//

const label& patchIDHull  = mesh.boundaryMesh().findPatchID("hullWall");
const label& patchIDPropeller = mesh.boundaryMesh().findPatchID("propellerWall");

fixedValueFvPatchField<vector>& V_hull = 
			refCast<fixedValueFvPatchField<vector>>(Uinertial.boundaryFieldRef()[patchIDHull]);
fixedValueFvPatchField<vector>& V_propeller =
                        refCast<fixedValueFvPatchField<vector>>(Uinertial.boundaryFieldRef()[patchIDPropeller]);

// Access the face center positions for each patch
const vectorField& Cf_hull = mesh.Cf().boundaryField()[patchIDHull];
const vectorField& Cf_propeller = mesh.Cf().boundaryField()[patchIDPropeller];


                forAll(V_hull, ii)
                {
                        V_hull[ii] = myVector.value() ^  (Cf_hull[ii]);
                }
                forAll(V_propeller, ii)
                {
                        V_propeller[ii] = myVector.value() ^  (Cf_propeller[ii]);
                }

//*********************************************************************** //
