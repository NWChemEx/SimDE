/*
 * Copyright 2026 NWChemEx-Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once
#include <pluginplay/property_type/property_type.hpp>
#include <simde/types.hpp>

namespace simde {

/** @brief Computes the electronic energy with a correlated method, expanding
 *         the correlated wavefunction about a reference wavefunction.
 *
 *  Modules satisfying this property type start from a converged reference
 *  wavefunction, *e.g.*, that of an SCF calculation, and account for the
 *  electron correlation it misses, *e.g.*, with configuration interaction
 *  (CI), perturbation theory, or coupled cluster.
 *
 *  The Hamiltonian is the electronic Hamiltonian, so the energy is the
 *  electronic energy, *i.e.*, it includes the energy of the reference, not
 *  just the correlation energy, but not the nuclear-nuclear repulsion. The
 *  inputs mirror those of SCF, with the AOs replaced by the reference whose
 *  orbitals the correlated wavefunction is expanded in.
 *
 *  @tparam ReferenceType The type of the reference wavefunction, *e.g.*,
 *                        type::rscf_wf for a restricted SCF reference.
 */
template<typename ReferenceType>
DECLARE_TEMPLATED_PROPERTY_TYPE(CorrelatedEnergy, ReferenceType);

template<typename ReferenceType>
TEMPLATED_PROPERTY_TYPE_INPUTS(CorrelatedEnergy, ReferenceType) {
    using hamiltonian_type = const type::electronic_hamiltonian&;
    using reference_type   = const ReferenceType&;
    auto rv                = pluginplay::declare_input()
                .template add_field<hamiltonian_type>("Hamiltonian")
                .template add_field<reference_type>("Reference");
    rv["Hamiltonian"].set_description(
      "The electronic Hamiltonian of the system");
    rv["Reference"].set_description(
      "The wavefunction the correlated wavefunction is expanded about");
    return rv;
}

template<typename ReferenceType>
TEMPLATED_PROPERTY_TYPE_RESULTS(CorrelatedEnergy, ReferenceType) {
    auto rv = pluginplay::declare_result().add_field<type::tensor>("Energy");
    rv["Energy"].set_description(
      "The electronic energy, i.e., the energy of the reference plus the "
      "correlation energy");
    return rv;
}

/// Property type for correlated methods about a restricted SCF reference
using restricted_correlated_energy = CorrelatedEnergy<type::rscf_wf>;

} // namespace simde
